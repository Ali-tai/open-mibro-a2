/* Applications : activité, cardio, chrono, minuteur, météo, lampe */
#include "ui.h"
lv_obj_t *hr_graph(lv_obj_t *par, int w, int h);

static lv_obj_t *a1, *a2, *a3, *a4, *b1, *b2, *ring_o;
static void put(lv_obj_t *l, const char *s) { if(lv_strcmp(lv_label_get_text(l), s)) lv_label_set_text(l, s); }
static lv_obj_t *canvas(lv_obj_t *p, lv_event_cb_t cb) { lv_obj_t *o = box(p, SCR, SCR); lv_obj_add_event_cb(o, cb, LV_EVENT_DRAW_MAIN, NULL); return o; }

/* ---------- Activité : une seule couronne, un tiers par objectif ---------- */
static int metric;
static int act_pct(int i)
{
    int v = i == 0 ? data.steps * 100 / data.steps_goal : i == 1 ? data.kcal * 100 / data.kcal_goal : data.active * 100 / data.active_goal;
    return LV_MIN(v, 100);
}
static void act_draw(lv_event_t *e)
{
    lv_layer_t *l = lv_event_get_layer(e); lv_area_t a = obj_area(lv_event_get_target(e));
    for(int i = 0; i < 3; i++) {
        int s = 270 + i * 120 + 8, w = i == metric ? 22 : 12;
        draw_arc(l, a.x1 + CX, a.y1 + CX, 170, w, s, s + 104, C_CARD2, LV_OPA_COVER);
        draw_arc(l, a.x1 + CX, a.y1 + CX, 170, w, s, s + 104 * act_pct(i) / 100, i == metric ? accent() : C_TEXT, LV_OPA_COVER);
    }
}
static void act_tick(void)
{
    static const char *ic[3] = {I_WALK, I_FLAME, I_RUN};
    char b[32]; int v = metric == 0 ? data.steps : metric == 1 ? data.kcal : data.active;
    int g = metric == 0 ? data.steps_goal : metric == 1 ? data.kcal_goal : data.active_goal;
    lv_snprintf(b, sizeof b, "%d", v);
    if(lv_strcmp(lv_label_get_text(a2), b)) lv_obj_invalidate(ring_o);
    put(a1, ic[metric]); put(a2, b);
    lv_snprintf(b, sizeof b, metric == 0 ? "pas sur %d" : metric == 1 ? "kcal sur %d" : "min actives sur %d", g); put(a3, b);
    lv_snprintf(b, sizeof b, "%d%%", act_pct(metric)); put(a4, b);
}
static void act_next(lv_event_t *e) { (void)e; metric = (metric + 1) % 3; port_vibrate(10); lv_obj_invalidate(ring_o); act_tick(); }
void page_activity(lv_obj_t *p)
{
    ring_o = canvas(p, act_draw);
    a1 = text(p, &ic32, accent(), ""); lv_obj_align(a1, LV_ALIGN_CENTER, 0, -78);
    a2 = text(p, &f56, C_TEXT, "");    lv_obj_align(a2, LV_ALIGN_CENTER, 0, -26);
    a3 = text(p, &f18, C_MUTED, "");   lv_obj_align(a3, LV_ALIGN_CENTER, 0, 18);
    a4 = text(p, &f30, accent(), "");  lv_obj_align(a4, LV_ALIGN_CENTER, 0, 62);
    lv_obj_add_event_cb(p, act_next, LV_EVENT_CLICKED, NULL);
    page_tick(p, act_tick, 500);
}

/* ---------- Cardio ---------- */
static void beat(void *o, int32_t v) { lv_obj_set_style_text_opa(o, v, 0); }
static void heart_tick(void)
{
    char b[40]; lv_snprintf(b, sizeof b, "%d", data.hr); put(a2, b);
    lv_snprintf(b, sizeof b, "min. %d   max. %d", data.hr_min, data.hr_max); put(a3, b);
    lv_obj_invalidate(a4); anim_int(a1, beat, 255, 90, 500, 0, NULL);
}
void page_heart(lv_obj_t *p)
{
    a1 = text(p, &ic32, accent(), I_HEART); lv_obj_align(a1, LV_ALIGN_CENTER, 0, -128);
    a2 = text(p, &f104, C_TEXT, ""); lv_obj_align(a2, LV_ALIGN_CENTER, 0, -62);
    lv_obj_align(text(p, &f18, C_MUTED, "battements par minute"), LV_ALIGN_CENTER, 0, 2);
    a4 = hr_graph(p, 270, 72); lv_obj_align(a4, LV_ALIGN_CENTER, 0, 60);
    a3 = text(p, &f18, C_MUTED, ""); lv_obj_align(a3, LV_ALIGN_CENTER, 0, 122);
    page_tick(p, heart_tick, 1000);
}

/* ---------- Chrono ---------- */
static void chr_draw(lv_event_t *e)
{
    lv_layer_t *l = lv_event_get_layer(e); lv_area_t a = obj_area(lv_event_get_target(e));
    int s = chrono_ms() / 1000 % 60;
    for(int i = 0; i < 60; i++)
        draw_ray(l, a.x1 + CX, a.y1 + CX, 160, 172, i * 60, 4, chrono_ms() && i <= s ? accent() : C_CARD2, LV_OPA_COVER);
}
static int chr_s;
static void chr_tick(void)
{
    char b[48]; uint32_t t = chrono_ms();
    lv_snprintf(b, sizeof b, "%02d:%02d", (int)(t / 60000), (int)(t / 1000 % 60)); put(a1, b);
    lv_snprintf(b, sizeof b, ".%02d", (int)(t / 10 % 100)); put(a2, b);
    if((int)(t / 1000) != chr_s) { chr_s = t / 1000; lv_obj_invalidate(ring_o); }
    if(lap_n) lv_snprintf(b, sizeof b, "Tour %d   %02d:%02d.%02d", lap_n, (int)(laps[0] / 60000), (int)(laps[0] / 1000 % 60), (int)(laps[0] / 10 % 100));
    else lv_snprintf(b, sizeof b, t ? " " : "Prêt");
    put(a3, b);
    put(lv_obj_get_child(b1, 0), chrono_running() ? I_PAUSE : I_PLAY);
    put(lv_obj_get_child(b2, 0), chrono_running() ? I_FLAG : I_RESET);
}
static void chr_go(lv_event_t *e) { (void)e; chrono_toggle(); port_vibrate(20); chr_tick(); }
static void chr_lap(lv_event_t *e)
{
    (void)e; if(chrono_running()) chrono_lap(); else { chrono_reset(); lv_obj_invalidate(ring_o); }
    port_vibrate(15); chr_tick();
}
void page_chrono(lv_obj_t *p)
{
    ring_o = canvas(p, chr_draw); chr_s = -1;
    a1 = text(p, &f56, C_TEXT, "");  lv_obj_set_width(a1, 170); lv_obj_align(a1, LV_ALIGN_CENTER, -26, -52);
    a2 = text(p, &f56, accent(), ""); lv_obj_set_width(a2, 90); lv_obj_set_style_text_align(a2, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_align(a2, LV_ALIGN_CENTER, 100, -52);
    a3 = text(p, &f22, C_MUTED, ""); lv_obj_align(a3, LV_ALIGN_CENTER, 0, 0);
    b2 = round_btn(p, I_RESET, 72, C_CARD2, C_TEXT, chr_lap, NULL); lv_obj_align(b2, LV_ALIGN_CENTER, -48, 72);
    b1 = round_btn(p, I_PLAY, 72, accent(), C_INK, chr_go, NULL);   lv_obj_align(b1, LV_ALIGN_CENTER, 48, 72);
    page_tick(p, chr_tick, 33);
}

/* ---------- Minuteur ---------- */
static int pick = 5, tm_deg;
static void tm_draw(lv_event_t *e)
{
    lv_layer_t *l = lv_event_get_layer(e); lv_area_t a = obj_area(lv_event_get_target(e));
    draw_arc(l, a.x1 + CX, a.y1 + CX, 172, 14, 0, 360, C_CARD2, LV_OPA_COVER);
    int d = timer_active() ? (int)((int64_t)timer_left() * 360 / timer_total()) : 360;
    draw_arc(l, a.x1 + CX, a.y1 + CX, 172, 14, 270, 270 + d, accent(), LV_OPA_COVER);
}
static void tm_tick(void)
{
    char b[16]; bool on = timer_active(); int s = on ? (timer_left() + 999) / 1000 : pick * 60;
    lv_snprintf(b, sizeof b, "%d:%02d", s / 60, s % 60); put(a1, b);
    put(a3, on ? (timer_running() ? "en cours" : "en pause") : "minutes");
    put(lv_obj_get_child(b1, 0), on ? I_TRASH : I_MINUS);
    if(on) lv_obj_add_flag(b2, LV_OBJ_FLAG_HIDDEN); else lv_obj_remove_flag(b2, LV_OBJ_FLAG_HIDDEN);
    lv_obj_align(b1, LV_ALIGN_CENTER, on ? -44 : -88, on ? 72 : 62);
    lv_obj_align(a4, LV_ALIGN_CENTER, on ? 44 : 0, on ? 72 : 84);
    put(lv_obj_get_child(a4, 0), timer_running() ? I_PAUSE : I_PLAY);
    int d = on ? (int)((int64_t)timer_left() * 360 / timer_total()) : 360;
    if(d != tm_deg) { tm_deg = d; lv_obj_invalidate(ring_o); }
}
static void tm_minus(lv_event_t *e) { (void)e; if(timer_active()) timer_stop(); else if(pick > 1) pick--; port_vibrate(12); tm_tick(); }
static void tm_plus(lv_event_t *e) { (void)e; if(pick < 90) pick++; port_vibrate(12); tm_tick(); }
static void tm_go(lv_event_t *e) { (void)e; if(timer_active()) timer_toggle(); else timer_start(pick * 60); port_vibrate(20); tm_tick(); }
void page_timer(lv_obj_t *p)
{
    ring_o = canvas(p, tm_draw); tm_deg = -1;
    a1 = text(p, &f104, C_TEXT, ""); lv_obj_align(a1, LV_ALIGN_CENTER, 0, -58);
    a3 = text(p, &f22, C_MUTED, ""); lv_obj_align(a3, LV_ALIGN_CENTER, 0, 6);
    b1 = round_btn(p, I_MINUS, 62, C_CARD2, C_TEXT, tm_minus, NULL);
    b2 = round_btn(p, I_PLUS, 62, C_CARD2, C_TEXT, tm_plus, NULL); lv_obj_align(b2, LV_ALIGN_CENTER, 88, 62);
    a4 = round_btn(p, I_PLAY, 72, accent(), C_INK, tm_go, NULL);
    page_tick(p, tm_tick, 200);
}

/* ---------- Météo ---------- */
void page_weather(lv_obj_t *p)
{
    char b[40];
    lv_obj_align(text(p, &ic32, accent(), sky_icon(data.sky)), LV_ALIGN_CENTER, 0, -124);
    lv_snprintf(b, sizeof b, "%d°", data.temp);
    lv_obj_align(text(p, &f104, C_TEXT, b), LV_ALIGN_CENTER, 10, -56);
    lv_snprintf(b, sizeof b, "max. %d°   min. %d°", data.temp_hi, data.temp_lo);
    lv_obj_align(text(p, &f18, C_MUTED, b), LV_ALIGN_CENTER, 0, 8);
    static const int8_t dt[4] = {0, 1, 2, 1}, sk[4] = {1, 0, 0, 2};
    for(int i = 0; i < 4; i++) {
        int x = -96 + i * 64, y = (i == 0 || i == 3) ? 62 : 72;
        lv_snprintf(b, sizeof b, "%dh", (now.h + 1 + i * 2) % 24);
        lv_obj_align(text(p, &f18, C_MUTED, b), LV_ALIGN_CENTER, x, y - 16);
        lv_obj_align(text(p, &ic24, C_TEXT, sky_icon(sk[i])), LV_ALIGN_CENTER, x, y + 12);
        lv_snprintf(b, sizeof b, "%d°", data.temp + dt[i]);
        lv_obj_align(text(p, &f22, C_TEXT, b), LV_ALIGN_CENTER, x, y + 42);
    }
}

/* ---------- Lampe ---------- */
static void torch_cb(lv_event_t *e)
{   /* blanc, puis rouge pour préserver la vision de nuit */
    static bool red; red = !red;
    lv_obj_set_style_bg_color(lv_event_get_target(e), lv_color_hex(red ? 0xFF1A00 : 0xFFFFFF), 0);
}
void page_torch(lv_obj_t *p)
{
    lv_obj_set_style_bg_color(p, lv_color_white(), 0);
    lv_obj_add_event_cb(p, torch_cb, LV_EVENT_CLICKED, NULL);
}

/* ---------- Respiration : un cercle qui guide le souffle ---------- */
static lv_obj_t *breath_c, *breath_lbl;
static void breath_set(void *o, int32_t v)
{
    lv_obj_set_size(o, v, v); lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0); lv_obj_center(o);
}
static void breath_phase(void)
{
    static int in = 0; in = !in;
    lv_label_set_text(breath_lbl, in ? "Inspirez" : "Expirez"); port_vibrate(12);
}
void page_breath(lv_obj_t *p)
{
    lv_obj_align(text(p, &f22, C_MUTED, "Respiration"), LV_ALIGN_CENTER, 0, -150);
    lv_obj_t *guide = box(p, 300, 300); lv_obj_center(guide);            /* cercle repère */
    lv_obj_set_style_radius(guide, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(guide, 2, 0); lv_obj_set_style_border_color(guide, C_CARD2, 0);
    breath_c = box(p, 120, 120);                                         /* cercle animé */
    lv_obj_set_style_bg_color(breath_c, accent(), 0); lv_obj_set_style_bg_opa(breath_c, LV_OPA_40, 0);
    lv_obj_set_style_radius(breath_c, LV_RADIUS_CIRCLE, 0); lv_obj_center(breath_c);
    breath_lbl = text(p, &f30, C_TEXT, "Inspirez"); lv_obj_center(breath_lbl);
    lv_anim_t a; lv_anim_init(&a);
    lv_anim_set_var(&a, breath_c); lv_anim_set_exec_cb(&a, breath_set);
    lv_anim_set_values(&a, 120, 292); lv_anim_set_duration(&a, 4000);
    lv_anim_set_playback_duration(&a, 4000); lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out); lv_anim_start(&a);
    page_tick(p, breath_phase, 4000);
}

/* ---------- Réglages : interrupteurs maison, dans notre style ---------- */
static void toggle_draw(lv_obj_t *t, bool on)
{
    lv_obj_set_style_bg_color(t, on ? accent() : C_CARD2, 0);
    lv_obj_t *knob = lv_obj_get_child(t, 0);
    lv_obj_align(knob, on ? LV_ALIGN_RIGHT_MID : LV_ALIGN_LEFT_MID, on ? -4 : 4, 0);
    lv_obj_set_style_bg_color(knob, on ? C_INK : C_TEXT, 0);
}
static void fmt_cb(lv_event_t *e)
{
    lv_obj_t *t = lv_event_get_target(e);
    cfg.fmt12 = !cfg.fmt12; cfg_changed(); port_vibrate(15);
    toggle_draw(t, !cfg.fmt12);                 /* interrupteur = "24 h actif" */
}
static lv_obj_t *toggle_row(lv_obj_t *p, int y, const char *label, bool on, lv_event_cb_t cb)
{
    lv_obj_t *l = text(p, &f22, C_TEXT, label); lv_obj_align(l, LV_ALIGN_TOP_LEFT, 54, y + 6);
    lv_obj_t *t = box(p, 60, 32); lv_obj_align(t, LV_ALIGN_TOP_RIGHT, -54, y);
    lv_obj_set_style_radius(t, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(t, LV_OPA_COVER, 0);
    lv_obj_add_flag(t, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_ext_click_area(t, 10);
    lv_obj_t *knob = box(t, 24, 24); lv_obj_set_style_radius(knob, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(knob, LV_OPA_COVER, 0);
    toggle_draw(t, on);
    lv_obj_add_event_cb(t, cb, LV_EVENT_CLICKED, NULL);
    return t;
}
static void open_style_cb(lv_event_t *e) { (void)e; go(page_style, FROM_NONE); }
void page_settings(lv_obj_t *p)
{
    lv_obj_align(text(p, &f30, C_TEXT, "Réglages"), LV_ALIGN_TOP_MID, 0, 40);
    toggle_row(p, 110, "Format 24 h", !cfg.fmt12, fmt_cb);
    lv_obj_t *b = box(p, 252, 52); lv_obj_align(b, LV_ALIGN_TOP_MID, 0, 170);
    lv_obj_set_style_radius(b, 26, 0); lv_obj_set_style_bg_color(b, C_CARD, 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0); lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_center(text(b, &f22, accent(), "Style & couleurs"));
    lv_obj_add_event_cb(b, open_style_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *bat = text(p, &f18, C_TEXT, "");
    lv_label_set_text_fmt(bat, "Batterie  %d%%  ·  %d.%02d V  ·  ~%d j",
        data.batt, data.batt_mv / 1000, (data.batt_mv % 1000) / 10, data.batt_days);
    lv_obj_align(bat, LV_ALIGN_BOTTOM_MID, 0, -72);
    lv_obj_align(text(p, &f18, C_MUTED, "Mibro A2 · 350 mAh · notre firmware"), LV_ALIGN_BOTTOM_MID, 0, -46);
}
