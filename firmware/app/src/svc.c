#include "svc.h"
#include "ui.h"
#include "lvgl.h"
#include <string.h>

svc_time_t now;
notif_t notifs[NOTIF_MAX];
int notif_n;
cfg_t cfg = { 0xA2, FACE_MERIDIEN, 0, { COMP_STEPS, COMP_HR, COMP_WEATHER }, 0, 0 };

uint32_t ms_now(void) { return lv_tick_get(); }
void cfg_changed(void) { port_cfg_save(&cfg, sizeof cfg); }

static void cpy(char *d, const char *s, int n)
{   /* coupe proprement, sans casser un caractère UTF-8 */
    int l = strlen(s);
    if(l >= n) { l = n - 1; while(l > 0 && (s[l] & 0xC0) == 0x80) l--; }
    memcpy(d, s, l); d[l] = 0;
}

void notif_push(const char *app, const char *title, const char *body)
{
    notif_t n = {0};
    cpy(n.app, app, sizeof n.app); cpy(n.title, title, sizeof n.title); cpy(n.body, body, sizeof n.body);
    n.h = now.h; n.m = now.m; n.count = 1;
    for(int i = 0; i < notif_n; i++)               /* même source : on regroupe */
        if(!strcmp(notifs[i].app, n.app) && !strcmp(notifs[i].title, n.title)) {
            n.count = notifs[i].count + 1; notif_remove(i); break;
        }
    if(notif_n == NOTIF_MAX) notif_n--;
    memmove(notifs + 1, notifs, notif_n * sizeof n);
    notifs[0] = n; notif_n++;
    ui_notif_arrived();
}
void notif_remove(int i)
{
    if(i < 0 || i >= notif_n) return;
    memmove(notifs + i, notifs + i + 1, (notif_n - i - 1) * sizeof *notifs);
    notif_n--;
}

/* Chrono */
static bool c_run; static uint32_t c_t0, c_acc;
uint32_t laps[3]; int lap_n;
bool chrono_running(void) { return c_run; }
uint32_t chrono_ms(void) { return c_acc + (c_run ? ms_now() - c_t0 : 0); }
void chrono_toggle(void) { if(c_run) c_acc = chrono_ms(); else c_t0 = ms_now(); c_run = !c_run; }
void chrono_reset(void) { c_run = false; c_acc = 0; lap_n = 0; }
void chrono_lap(void) { laps[2] = laps[1]; laps[1] = laps[0]; laps[0] = chrono_ms(); lap_n++; }

/* Minuteur */
static bool t_run; static int t_total, t_left; static uint32_t t_t0;
bool timer_running(void) { return t_run; }
bool timer_active(void) { return t_total > 0; }
int timer_total(void) { return t_total; }
int timer_left(void) { int l = t_run ? t_left - (int)(ms_now() - t_t0) : t_left; return l < 0 ? 0 : l; }
void timer_start(int s) { t_total = t_left = s * 1000; t_t0 = ms_now(); t_run = true; }
void timer_toggle(void) { if(t_run) t_left = timer_left(); else t_t0 = ms_now(); t_run = !t_run; }
void timer_stop(void) { t_run = false; t_total = t_left = 0; }

void svc_tick(void)
{
    if(t_run && timer_left() == 0) {
        timer_stop(); port_vibrate(600);
        notif_push("Minuteur", "Temps écoulé", "Le minuteur est terminé.");
    }
}
