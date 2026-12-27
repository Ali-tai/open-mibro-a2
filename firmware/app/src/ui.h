#pragma once
#include "theme.h"
#include "svc.h"

/* Navigation. Une page = une fonction qui remplit un conteneur de 360 x 360.
 * Elle peut enregistrer une fonction de mise à jour avec page_tick(). */
typedef void (*page_fn)(lv_obj_t *page);
typedef enum { FROM_NONE, FROM_BOTTOM, FROM_TOP, FROM_RIGHT, FROM_LEFT } from_t;

void ui_init(void);
void ui_tick(void);
void ui_button(int which);            /* 0 = haut, 1 = bas */
void ui_notif_arrived(void);
void go(page_fn fn, from_t from);
void go_home(void);
void page_tick(lv_obj_t *page, void (*fn)(void), int period_ms);
page_fn current_page(void);

/* Pages */
void page_face(lv_obj_t *p);   void page_style(lv_obj_t *p);
void page_menu(lv_obj_t *p);   void page_widgets(lv_obj_t *p);
void page_notifs(lv_obj_t *p); void page_activity(lv_obj_t *p);
void page_heart(lv_obj_t *p);  void page_chrono(lv_obj_t *p);
void page_timer(lv_obj_t *p);  void page_weather(lv_obj_t *p);
void page_torch(lv_obj_t *p);
void page_breath(lv_obj_t *p); void page_settings(lv_obj_t *p);

bool style_swipe(lv_dir_t d);
bool notif_swipe(lv_obj_t *page, lv_point_t at);

/* Petites briques réutilisables */
lv_obj_t *box(lv_obj_t *par, int w, int h);
lv_obj_t *text(lv_obj_t *par, const lv_font_t *f, lv_color_t c, const char *s);
lv_obj_t *round_btn(lv_obj_t *par, const char *icon, int size, lv_color_t bg, lv_color_t fg, lv_event_cb_t cb, void *u);
void anim_int(void *obj, lv_anim_exec_xcb_t cb, int a, int b, int ms, int delay, lv_anim_path_cb_t path);
void draw_arc(lv_layer_t *l, int cx, int cy, int r, int w, int a0, int a1, lv_color_t c, lv_opa_t o);
void draw_ray(lv_layer_t *l, int cx, int cy, int r0, int r1, int deg10, int w, lv_color_t c, lv_opa_t o);
lv_area_t obj_area(lv_obj_t *o);
const char *sky_icon(int sky);
void comp_get(int type, const char **icon, char *buf, int n, int *pct);
extern const char *jours[7], *jours3[7], *mois[12];
