/* Pont entre l'interface et la page web du simulateur.
 * Sur la montre, ce fichier est remplacé par les pilotes écran et tactile. */
#include "ui.h"
#include <string.h>
#define X(n) __attribute__((export_name(n)))
__attribute__((import_module("env"), import_name("save"))) void js_save(const void *p, int n);
__attribute__((import_module("env"), import_name("vibrate"))) void js_vibrate(int ms);
void port_cfg_save(const void *p, int n) { js_save(p, n); }
void port_vibrate(int ms) { js_vibrate(ms); }
void sim_init(void); void sim_tick(void); void sim_effort(int);

static uint16_t fb[SCR * SCR];                    /* image affichée */
static uint16_t part[SCR * 60];                   /* tampon partiel, comme sur la montre */
static char io[256];
static lv_indev_t *indev; static uint32_t ms, px; static int tx, ty, td;
static uint32_t tick(void) { return ms; }
static void flush(lv_display_t *d, const lv_area_t *a, uint8_t *m)
{
    int w = lv_area_get_width(a);
    for(int y = a->y1; y <= a->y2; y++, m += w * 2) memcpy(&fb[y * SCR + a->x1], m, w * 2);
    px += w * lv_area_get_height(a);
    lv_display_flush_ready(d);
}
static void touch(lv_indev_t *i, lv_indev_data_t *d)
{ (void)i; d->point.x = tx; d->point.y = ty; d->state = td ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED; }

X("w_time") void w_time(int h, int m, int s, int c, int wd, int md, int mo)
{ now.h = h; now.m = m; now.s = s; now.ms = c; now.wday = wd; now.mday = md; now.mon = mo; }
X("w_init") void w_init(int cfg_len)
{
    if(cfg_len == sizeof cfg && (uint8_t)io[0] == cfg.magic) {
        cfg_t c; memcpy(&c, io, sizeof c);
        if(c.face < FACES && c.accent < ACCENTS && c.comp[0] < COMPS && c.comp[1] < COMPS && c.comp[2] < COMPS) cfg = c;
    }
    lv_init(); lv_tick_set_cb(tick);
    lv_display_t *d = lv_display_create(SCR, SCR);
    lv_display_set_color_format(d, LV_COLOR_FORMAT_RGB565);
    lv_display_set_flush_cb(d, flush);
    lv_display_set_buffers(d, part, NULL, sizeof part, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_indev_t *i = lv_indev_create(); lv_indev_set_type(i, LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(i, touch);
    lv_indev_set_long_press_time(i, 550);
    lv_indev_set_mode(i, LV_INDEV_MODE_EVENT);         /* lu à chaque pas, voir w_step */
    indev = i;
    sim_init(); ui_init();
}
X("w_step") int w_step(int t) { ms = t; px = 0; sim_tick(); lv_indev_read(indev); ui_tick(); lv_timer_handler(); return px; }
X("w_touch") void w_touch(int x, int y, int d) { tx = x; ty = y; td = d; }
X("w_button") void w_button(int b) { ui_button(b); }
X("w_effort") void w_effort(int on) { sim_effort(on); }
X("w_batt") void w_batt(int v) { data.batt = v; }
X("w_fb") void *w_fb(void) { return fb; }
X("w_io") void *w_io(void) { return io; }
X("w_notify") void w_notify(void)                 /* io = app\0titre\0texte\0 */
{ const char *a = io, *t = a + strlen(a) + 1, *b = t + strlen(t) + 1; notif_push(a, t, b); }
X("w_mem") int w_mem(int k)
{ lv_mem_monitor_t m; lv_mem_monitor(&m); return k ? (int)m.max_used : (int)(m.total_size - m.free_size); }
