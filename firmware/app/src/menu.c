/* Menu orbital : les applications tournent autour du nom de celle du haut. */
#include "ui.h"
#include <math.h>

typedef struct { const char *name, *icon; page_fn page; } app_t;
static const app_t apps[] = {
    {"Activité", I_RUN, page_activity},  {"Cardio", I_BEAT, page_heart},
    {"Chrono", I_CHRONO, page_chrono},   {"Minuteur", I_HOUR, page_timer},
    {"Météo", I_CLOUD, page_weather},    {"Messages", I_MSG, page_notifs},
    {"Lampe", I_BULB, page_torch},       {"Respiration", I_LUNGS, page_breath},
    {"Réglages", I_SETTINGS, page_settings}, {"Style", I_STYLE, page_style},
};
#define N 10
#define STEP (3600 / N)
static lv_obj_t *it[N], *ic[N], *title, *glance;
static int angle, radius = 126, focus = -1; /* angle en dixièmes de degré */
static int saved; static bool dragging; static int drag_sum; static float drag_last;

static void glance_text(int i, char *b, int n)
{
    page_fn pg = apps[i].page;
    if(pg == page_activity) lv_snprintf(b, n, "%d pas", data.steps);
    else if(pg == page_heart) lv_snprintf(b, n, "%d bpm", data.hr);
    else if(pg == page_chrono) { uint32_t s = chrono_ms() / 1000; lv_snprintf(b, n, s ? "%02d:%02d" : "Prêt", (int)(s / 60), (int)(s % 60)); }
    else if(pg == page_timer) { if(timer_active()) lv_snprintf(b, n, "%d:%02d", timer_left() / 60000, timer_left() / 1000 % 60); else lv_snprintf(b, n, "Aucun"); }
    else if(pg == page_weather) lv_snprintf(b, n, "%d° max. %d°", data.temp, data.temp_hi);
    else if(pg == page_notifs) lv_snprintf(b, n, notif_n ? "%d à lire" : "Tout est lu", notif_n);
    else if(pg == page_torch) lv_snprintf(b, n, "Écran blanc");
    else if(pg == page_breath) lv_snprintf(b, n, "Se détendre");
    else if(pg == page_settings) lv_snprintf(b, n, "Heure, unités");
    else lv_snprintf(b, n, "Cadran, couleur");
}
static void center(void)
{
    char b[32]; glance_text(focus, b, sizeof b);
    lv_label_set_text(title, apps[focus].name);
    if(lv_strcmp(lv_label_get_text(glance), b)) lv_label_set_text(glance, b);
}
static void place(void)
{
    int best = 0, bd = 9999;
    for(int i = 0; i < N; i++) {
        int a = ((i * STEP + angle) % 3600 + 3600) % 3600, d = a > 1800 ? 3600 - a : a;
        if(d < bd) { bd = d; best = i; }
        int size = d < STEP ? 82 - 24 * d / STEP : 58;                 /* grossit en approchant du haut */
        float r = a * 0.1f * 3.14159f / 180;
        lv_obj_set_size(it[i], size, size);
        lv_obj_set_pos(it[i], CX + (int)lroundf(sinf(r) * radius) - size / 2, CX - (int)lroundf(cosf(r) * radius) - size / 2);
    }
    if(best != focus) {
        focus = best; if(dragging) port_vibrate(8);
        for(int i = 0; i < N; i++) {
            lv_obj_set_style_bg_color(it[i], i == focus ? accent() : C_CARD, 0);
            lv_obj_set_style_text_color(ic[i], i == focus ? C_INK : C_TEXT, 0);
        }
        center();
    }
}
static void set_angle(void *o, int32_t v) { (void)o; angle = v; place(); }
static void set_radius(void *o, int32_t v) { (void)o; radius = v; place(); }

static float touch_angle(void)
{
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    return atan2f(p.x - CX, CX - p.y) * 1800 / 3.14159f;
}
static void drag_cb(lv_event_t *e)
{
    lv_event_code_t c = lv_event_get_code(e); lv_obj_t *page = lv_event_get_current_target(e);
    if(c == LV_EVENT_PRESSED) { lv_anim_delete(page, set_angle); dragging = true; drag_sum = 0; drag_last = touch_angle(); }
    else if(c == LV_EVENT_PRESSING && dragging) {
        float a = touch_angle(), d = a - drag_last;
        if(d > 1800) d -= 3600; if(d < -1800) d += 3600;
        drag_last = a; drag_sum += LV_ABS((int)d); angle += (int)d; place();
    } else if(c == LV_EVENT_RELEASED && dragging) {
        dragging = false;
        int t = (angle >= 0 ? angle + STEP / 2 : angle - STEP / 2) / STEP * STEP;
        anim_int(page, set_angle, angle, t, 220, 0, lv_anim_path_overshoot); saved = t;
    }
}
static void open_cb(lv_event_t *e)
{
    if(drag_sum > 60) return;                                       /* c'était une rotation */
    int i = (int)(intptr_t)lv_event_get_user_data(e);
    saved = -i * STEP; go(apps[i].page, apps[i].page == page_style ? FROM_NONE : FROM_RIGHT);
}
static void open_center(lv_event_t *e)
{
    (void)e; if(drag_sum > 60) return;
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    int dx = p.x - CX, dy = p.y - CX;
    if(dx * dx + dy * dy < 80 * 80) { saved = -focus * STEP; go(apps[focus].page, apps[focus].page == page_style ? FROM_NONE : FROM_RIGHT); }
}
void page_menu(lv_obj_t *p)
{
    focus = -1; dragging = false;
    title = text(p, &f30, C_TEXT, ""); glance = text(p, &f18, C_MUTED, "");
    lv_obj_align(title, LV_ALIGN_CENTER, 0, -8); lv_obj_align(glance, LV_ALIGN_CENTER, 0, 24);
    for(int i = 0; i < N; i++) {
        it[i] = box(p, 58, 58);
        lv_obj_set_style_radius(it[i], LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(it[i], LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(it[i], C_CARD, 0);
        lv_obj_add_flag(it[i], LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_EVENT_BUBBLE);
        lv_obj_add_event_cb(it[i], open_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        ic[i] = text(it[i], &ic32, C_TEXT, apps[i].icon); lv_obj_center(ic[i]);
    }
    lv_obj_add_event_cb(p, drag_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(p, drag_cb, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(p, drag_cb, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(p, open_center, LV_EVENT_CLICKED, NULL);
    angle = saved - 500; radius = 70; place();
    anim_int(p, set_angle, saved - 500, saved, 420, 60, lv_anim_path_ease_out);
    anim_int(p, set_radius, 70, 126, 420, 60, lv_anim_path_overshoot);
    page_tick(p, center, 500);
}
