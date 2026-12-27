/* Services : tout ce que l'interface a besoin de savoir.
 * L'interface ne parle QU'À ce fichier. Sur PC, sim_data.c fournit des valeurs
 * simulées ; sur la montre, un autre fichier lira les vrais capteurs. */
#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef struct { int h, m, s, ms, wday /*0=dimanche*/, mday, mon /*0-11*/; } svc_time_t;
extern svc_time_t now;

typedef struct {
    int steps, steps_goal;
    int kcal, kcal_goal;
    int active, active_goal;          /* minutes actives */
    int hr, hr_min, hr_max;
    int batt;                         /* % */
    int batt_mv, batt_days;           /* tension estimée (mV) et autonomie (jours) — modèle 350 mAh */
    int temp, temp_hi, temp_lo, sky;  /* sky : 0 soleil, 1 nuage, 2 pluie */
} svc_data_t;
extern svc_data_t data;
void batt_model(void);                /* recalcule tension + autonomie depuis data.batt */

#define HR_HIST 60
extern int16_t hr_hist[HR_HIST];

/* --- Notifications : regroupées par application et expéditeur --- */
#define NOTIF_MAX 8
typedef struct { char app[16], title[28], body[96]; int h, m, count; } notif_t;
extern notif_t notifs[NOTIF_MAX];
extern int notif_n;
void notif_push(const char *app, const char *title, const char *body);
void notif_remove(int i);

/* --- Réglages mémorisés --- */
enum { FACE_MERIDIEN, FACE_AIGUILLES, FACE_INFO, FACE_COLONNE, FACE_MINIMAL, FACE_ARCS, FACES };
enum { COMP_STEPS, COMP_HR, COMP_BATT, COMP_WEATHER, COMP_KCAL, COMP_NONE, COMPS };
typedef struct { uint8_t magic, face, accent, comp[3], fmt12, units; } cfg_t;
extern cfg_t cfg;
void cfg_changed(void);               /* enregistre */

/* --- Chrono et minuteur : continuent quand l'écran change --- */
uint32_t ms_now(void);
void chrono_toggle(void); void chrono_reset(void);
bool chrono_running(void); uint32_t chrono_ms(void);
extern uint32_t laps[3]; extern int lap_n;
void chrono_lap(void);
void timer_start(int seconds); void timer_toggle(void); void timer_stop(void);
bool timer_running(void); bool timer_active(void);
int  timer_left(void); int timer_total(void);   /* en ms */

void svc_tick(void);                  /* à appeler régulièrement */

/* --- Fournis par la plateforme (PC ou montre) --- */
void port_cfg_save(const void *p, int len);
void port_vibrate(int ms);
