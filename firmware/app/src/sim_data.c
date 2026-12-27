/* Données SIMULÉES pour le PC. À remplacer par les capteurs sur la montre. */
#include "svc.h"
#include "lvgl.h"
svc_data_t data = { 6240, 8000, 318, 450, 34, 45, 72, 54, 131, 72, 4050, 7, 6, 8, 1, 1 };
int16_t hr_hist[HR_HIST];
static uint32_t last; static int effort;
void sim_effort(int on) { effort = on; }

/* Modèle batterie — specs manuel Mibro A2 : 350 mAh, 3,8 V nominal, coupure 4,35 V.
   % -> tension (courbe Li-ion simplifiée) et autonomie (~10 j à pleine charge). */
#define BATT_MAH   350
#define BATT_FULL_MV 4300
#define BATT_EMPTY_MV 3500
#define BATT_FULL_DAYS 10
void batt_model(void)
{
    if(data.batt < 0) data.batt = 0; if(data.batt > 100) data.batt = 100;
    data.batt_mv   = BATT_EMPTY_MV + data.batt * (BATT_FULL_MV - BATT_EMPTY_MV) / 100;
    data.batt_days = data.batt * BATT_FULL_DAYS / 100;
}
void sim_init(void) { for(int i = 0; i < HR_HIST; i++) hr_hist[i] = 70 + (lv_trigo_sin(i * 17) * 6 >> 15) + (int)lv_rand(0, 4); batt_model(); }
void sim_tick(void)
{
    if(lv_tick_get() - last < 1000) return;
    last = lv_tick_get();
    int target = effort ? 138 : 70;
    data.hr += (target - data.hr) / 6 + (int)lv_rand(0, 4) - 2;
    if(data.hr > data.hr_max) data.hr_max = data.hr;
    if(data.hr < data.hr_min) data.hr_min = data.hr;
    for(int i = 1; i < HR_HIST; i++) hr_hist[i - 1] = hr_hist[i];
    hr_hist[HR_HIST - 1] = data.hr;
    if(effort) { data.steps += 2 + lv_rand(0, 1); if(now.s % 5 == 0) data.kcal++; if(now.s == 0) data.active++; }
    /* décharge lente : plus vite en effort, pour voir le modèle vivre */
    if(now.s == 0 && data.batt > 0 && (int)lv_rand(0, effort ? 2 : 9) == 0) data.batt--;
    batt_model();
}
