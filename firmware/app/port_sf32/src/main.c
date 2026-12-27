/* Démarrage sur puce SiFli SF32LB56x (RT-Thread + LVGL).
 * EXPÉRIMENTAL : utilise l'écran et le tactile de la carte SiFli choisie à la
 * compilation, PAS ceux de la Mibro A2. À ne jamais écrire dans la montre. */
#include "rtthread.h"
#include "littlevgl2rtt.h"
#include "ui.h"
#include <time.h>

void sim_init(void); void sim_tick(void);          /* données simulées */
void port_cfg_save(const void *p, int n) { (void)p; (void)n; /* à faire : flash */ }
void port_vibrate(int ms) { (void)ms;              /* à faire : moteur */ }

int main(void)
{
    if(littlevgl2rtt_init("lcd") != RT_EOK) return -1;
    sim_init(); ui_init();
    while(1) {
        time_t t = time(NULL); struct tm d; localtime_r(&t, &d);
        now.h = d.tm_hour; now.m = d.tm_min; now.ms = lv_tick_get() % 1000;
        now.s = d.tm_sec; now.wday = d.tm_wday; now.mday = d.tm_mday; now.mon = d.tm_mon;
        sim_tick(); ui_tick();
        uint32_t w = lv_timer_handler();
        rt_thread_mdelay(w > 20 ? 20 : w < 1 ? 1 : w);
    }
}
