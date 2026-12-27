/* Navigation, transitions, gestes, bandeau de notification, briques communes */
#include "ui.h"
#include <string.h>

const uint32_t accent_hex[ACCENTS] = {
    0xD8F24B, 0x4CC2FF, 0xFF6B4A, 0x3DDC97, 0xFFB23E, 0xB79CFF, 0xFF7FB0, 0xF6F7F9 };
lv_color_t accent(void) { return lv_color_hex(accent_hex[cfg.accent % ACCENTS]); }

const char *jours[7]  = {"dimanche","lundi","mardi","mercredi","jeudi","vendredi","samedi"};
const char *jours3[7] = {"dim.","lun.","mar.","mer.","jeu.","ven.","sam."};
const char *mois[12]  = {"janv.","févr.","mars","avril","mai","juin","juil.","août","sept.","oct.","nov.","déc."};

static lv_obj_t *cur, *toast; static page_fn cur_fn;

/* ---------- briques ---------- */
lv_obj_t *box(lv_obj_t *par, int w, int h)
{
    lv_obj_t *o = lv_obj_create(par);
    lv_obj_remove_style_all(o);
    lv_obj_set_size(o, w, h);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    return o;
}
lv_obj_t *text(lv_obj_t *par, const lv_font_t *f, lv_color_t c, const char *s)
{
    lv_obj_t *l = lv_label_create(par);
    lv_obj_set_style_text_font(l, f, 0);
    lv_obj_set_style_text_color(l, c, 0);
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_text(l, s);
    return l;
}
static void press_cb(lv_event_t *e)
{   /* retour tactile : le bouton s'éclaircit sous le doigt */
    lv_obj_set_style_bg_opa(lv_event_get_target(e), lv_event_get_code(e) == LV_EVENT_PRESSED ? LV_OPA_60 : LV_OPA_COVER, 0);
}
lv_obj_t *round_btn(lv_obj_t *par, const char *icon, int size, lv_color_t bg, lv_color_t fg, lv_event_cb_t cb, void *u)
{
    lv_obj_t *b = box(par, size, size);
    lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(b, bg, 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
    lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_ext_click_area(b, 6);
    lv_obj_add_event_cb(b, press_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(b, press_cb, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(b, press_cb, LV_EVENT_PRESS_LOST, NULL);
    if(cb) lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, u);
    lv_obj_center(text(b, size > 60 ? &ic32 : &ic24, fg, icon));
    return b;
}
void anim_int(void *obj, lv_anim_exec_xcb_t cb, int a, int b, int ms, int delay, lv_anim_path_cb_t path)
{
    lv_anim_t n; lv_anim_init(&n);
    lv_anim_set_var(&n, obj); lv_anim_set_exec_cb(&n, cb);
    lv_anim_set_values(&n, a, b); lv_anim_set_duration(&n, ms); lv_anim_set_delay(&n, delay);
    lv_anim_set_path_cb(&n, path ? path : lv_anim_path_ease_out);
    lv_anim_start(&n);
}
lv_area_t obj_area(lv_obj_t *o) { lv_area_t a; lv_obj_get_coords(o, &a); return a; }

void draw_arc(lv_layer_t *l, int cx, int cy, int r, int w, int a0, int a1, lv_color_t c, lv_opa_t o)
{
    if(a1 <= a0) return;
    lv_draw_arc_dsc_t d; lv_draw_arc_dsc_init(&d);
    d.center.x = cx; d.center.y = cy; d.radius = r; d.width = w;
    d.start_angle = a0; d.end_angle = a1; d.color = c; d.opa = o; d.rounded = 1;
    lv_draw_arc(l, &d);
}
/* Trait partant du centre. Angle en dixièmes de degré, 0 = midi. */
void draw_ray(lv_layer_t *l, int cx, int cy, int r0, int r1, int d10, int w, lv_color_t c, lv_opa_t o)
{
    int d = d10 / 10, f = d10 % 10;
    int s = (lv_trigo_sin(d) * (10 - f) + lv_trigo_sin(d + 1) * f) / 10;
    int k = (lv_trigo_cos(d) * (10 - f) + lv_trigo_cos(d + 1) * f) / 10;
    lv_draw_line_dsc_t q; lv_draw_line_dsc_init(&q);
    q.color = c; q.width = w; q.opa = o; q.round_start = q.round_end = 1;
    q.p1.x = cx + (s * r0 + 16384) / 32768; q.p1.y = cy - (k * r0 + 16384) / 32768;
    q.p2.x = cx + (s * r1 + 16384) / 32768; q.p2.y = cy - (k * r1 + 16384) / 32768;
    lv_draw_line(l, &q);
}
const char *sky_icon(int s) { return s == 0 ? I_SUN : s == 1 ? I_CLOUD : I_RAIN; }
void comp_get(int t, const char **ic, char *b, int n, int *pct)
{
    *pct = -1; *ic = ""; b[0] = 0;
    switch(t) {
    case COMP_STEPS: *ic = I_WALK; *pct = data.steps * 100 / data.steps_goal;
        if(data.steps >= 1000) lv_snprintf(b, n, "%d,%dk", data.steps / 1000, data.steps % 1000 / 100);
        else lv_snprintf(b, n, "%d", data.steps);
        break;
    case COMP_HR:      *ic = I_HEART; lv_snprintf(b, n, "%d", data.hr); break;
    case COMP_BATT:    *ic = I_BATT;  lv_snprintf(b, n, "%d%%", data.batt); *pct = data.batt; break;
    case COMP_WEATHER: *ic = sky_icon(data.sky); lv_snprintf(b, n, "%d°", data.temp); break;
    case COMP_KCAL:    *ic = I_FLAME; lv_snprintf(b, n, "%d", data.kcal); *pct = data.kcal * 100 / data.kcal_goal; break;
    }
    if(*pct > 100) *pct = 100;
}

/* ---------- mises à jour périodiques attachées à une page ---------- */
static void tick_cb(lv_timer_t *t) { ((void (*)(void))lv_timer_get_user_data(t))(); }
static void tick_del(lv_event_t *e) { lv_timer_delete(lv_event_get_user_data(e)); }
void page_tick(lv_obj_t *p, void (*fn)(void), int ms)
{
    lv_timer_t *t = lv_timer_create(tick_cb, ms, (void *)fn);
    lv_obj_add_event_cb(p, tick_del, LV_EVENT_DELETE, t);
    fn();
}
page_fn current_page(void) { return cur_fn; }

/* ---------- transitions ---------- */
static void set_ty(void *o, int32_t v) { lv_obj_set_style_translate_y(o, v, 0); }
static void set_tx(void *o, int32_t v) { lv_obj_set_style_translate_x(o, v, 0); }
static void long_cb(lv_event_t *e)
{
    if(cur_fn == page_face) { lv_indev_wait_release(lv_indev_active()); port_vibrate(30); go(page_style, FROM_NONE); }
}

void go(page_fn fn, from_t from)
{
    lv_obj_t *old = cur, *p = box(lv_screen_active(), SCR, SCR);
    /* une seule page sortante à la fois : on termine les précédentes */
    lv_obj_t *scr = lv_screen_active();
    for(int i = lv_obj_get_child_count(scr) - 1; i >= 0; i--) {
        lv_obj_t *c = lv_obj_get_child(scr, i);
        if(c != p && c != old) lv_obj_delete(c);
    }
    lv_obj_set_style_bg_color(p, C_BG, 0); lv_obj_set_style_bg_opa(p, LV_OPA_COVER, 0);
    lv_obj_add_flag(p, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(p, long_cb, LV_EVENT_LONG_PRESSED, NULL);
    cur = p; cur_fn = fn;
    fn(p);
    if(!old) return;
    lv_anim_delete(old, set_tx); lv_anim_delete(old, set_ty);
    if(from == FROM_NONE) { lv_obj_delete(old); return; }
    bool vert = from == FROM_BOTTOM || from == FROM_TOP;
    int d = (from == FROM_BOTTOM || from == FROM_RIGHT) ? SCR : -SCR;
    lv_anim_exec_xcb_t f = vert ? set_ty : set_tx;
    f(p, d);
    anim_int(p, f, d, 0, 280, 0, lv_anim_path_ease_out);
    anim_int(old, f, 0, -d / 4, 280, 0, lv_anim_path_ease_out);
    lv_obj_remove_flag(old, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_delete_delayed(old, 300);
}
void go_home(void)
{
    if(cur_fn == page_face) return;
    from_t f = cur_fn == page_notifs ? FROM_BOTTOM : cur_fn == page_widgets ? FROM_TOP : cur_fn == page_style ? FROM_NONE : FROM_LEFT;
    go(page_face, f);
}
/* Détection des glissements. On la fait nous-mêmes : celle de LVGL s'annule dès
 * que deux lectures du tactile donnent la même position. */
static void on_swipe(lv_dir_t d, lv_point_t from)
{
    lv_indev_t *in = lv_indev_get_next(NULL);
    if(cur_fn == page_face) {
        page_fn n = d == LV_DIR_TOP ? page_widgets : d == LV_DIR_BOTTOM ? page_notifs : page_menu;
        lv_indev_wait_release(in);
        go(n, d == LV_DIR_TOP ? FROM_BOTTOM : d == LV_DIR_BOTTOM ? FROM_TOP : d == LV_DIR_LEFT ? FROM_RIGHT : FROM_LEFT);
    }
    else if(cur_fn == page_menu) return;                          /* il tourne */
    else if(cur_fn == page_style) { if(style_swipe(d)) lv_indev_wait_release(in); }
    else if(d == LV_DIR_RIGHT) {
        lv_indev_wait_release(in);
        go(cur_fn == page_notifs || cur_fn == page_widgets ? page_face : page_menu, FROM_LEFT);
    }
    else if(d == LV_DIR_LEFT && cur_fn == page_notifs) { if(notif_swipe(cur, from)) lv_indev_wait_release(in); }
}
static void swipe_poll(void)
{
    static bool down, done; static lv_point_t p0;
    lv_indev_t *in = lv_indev_get_next(NULL); lv_point_t p;
    if(lv_indev_get_state(in) != LV_INDEV_STATE_PRESSED) { down = false; return; }
    lv_indev_get_point(in, &p);
    if(!down) { down = true; done = toast && lv_indev_search_obj(toast, &p); p0 = p; return; }
    if(done) return;
    int dx = p.x - p0.x, dy = p.y - p0.y, ax = LV_ABS(dx), ay = LV_ABS(dy);
    if(LV_MAX(ax, ay) < 44) return;
    done = true;
    if(ax > ay) on_swipe(dx > 0 ? LV_DIR_RIGHT : LV_DIR_LEFT, p0);
    else on_swipe(dy > 0 ? LV_DIR_BOTTOM : LV_DIR_TOP, p0);
}
void ui_button(int b)
{
    port_vibrate(15);
    if(b == 0) { if(cur_fn == page_face) go(page_menu, FROM_RIGHT); else go_home(); }
    else       { if(cur_fn == page_widgets) go_home(); else go(page_widgets, FROM_BOTTOM); }
}

/* ---------- bandeau de notification ---------- */
static lv_timer_t *toast_t;
static void toast_kill(void)
{
    if(toast_t) { lv_timer_delete(toast_t); toast_t = NULL; }
    if(toast) { lv_obj_delete(toast); toast = NULL; }
}
static void toast_hide(lv_timer_t *t)
{
    (void)t; toast_t = NULL;                            /* timer à un coup : se supprime seul */
    if(!toast) return;
    anim_int(toast, set_ty, 0, -170, 220, 0, lv_anim_path_ease_in);
    lv_obj_delete_delayed(toast, 240); toast = NULL;
}
static void toast_click(lv_event_t *e) { (void)e; toast_kill(); if(cur_fn != page_notifs) go(page_notifs, FROM_TOP); }
void ui_notif_arrived(void)
{
    port_vibrate(80);
    if(cur_fn == page_notifs) { go(page_notifs, FROM_NONE); return; }
    if(cur_fn == page_torch || cur_fn == page_style) return;   /* ne pas déranger */
    toast_kill();
    notif_t *n = &notifs[0];
    toast = box(lv_layer_top(), 272, 96);
    lv_obj_align(toast, LV_ALIGN_TOP_MID, 0, 38);
    lv_obj_set_style_bg_color(toast, C_TEXT, 0); lv_obj_set_style_bg_opa(toast, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(toast, 40, 0);
    lv_obj_add_flag(toast, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(toast, toast_click, LV_EVENT_CLICKED, NULL);
    lv_obj_t *t = text(toast, &f22, C_INK, n->title), *b = text(toast, &f18, lv_color_hex(0x4A525E), n->body);
    for(int i = 0; i < 2; i++) {
        lv_obj_t *l = i ? b : t;
        lv_obj_set_width(l, i ? 216 : 230); lv_obj_set_height(l, i ? 24 : 28);
        lv_label_set_long_mode(l, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_align(l, LV_ALIGN_CENTER, 0, i ? 16 : -14);
    }
    anim_int(toast, set_ty, -170, 0, 320, 0, lv_anim_path_overshoot);
    set_ty(toast, -170);
    toast_t = lv_timer_create(toast_hide, 3800, NULL); lv_timer_set_repeat_count(toast_t, 1);
}

void ui_init(void)
{
    lv_obj_t *s = lv_screen_active();
    lv_obj_set_style_bg_color(s, C_BG, 0);
    lv_obj_remove_flag(s, LV_OBJ_FLAG_SCROLLABLE);
    go(page_face, FROM_NONE);
}
void ui_tick(void) { svc_tick(); swipe_poll(); }
