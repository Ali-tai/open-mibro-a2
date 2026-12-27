/* Cadrans et éditeur de style. L'éditeur affiche le vrai cadran :
 * on touche directement ce qu'on veut changer. */
#include "ui.h"
#include <stdlib.h>

static int disp_h(void) { if(!cfg.fmt12) return now.h; int h = now.h % 12; return h ? h : 12; }

static lv_obj_t *root, *art, *l_h, *l_m, *l_date, *c_box[3], *c_ic[3], *c_tx[3];
static int ncomp;   /* nombre de complications du cadran courant */
static bool editing; static int last_s, last_m, hand_h, hand_m, hand_s;

/* ---- dessin ---- */
static void ring_draw(lv_event_t *e)
{   /* Méridien : les secondes remplissent la couronne */
    lv_layer_t *l = lv_event_get_layer(e);
    for(int i = 0; i < 60; i++) {
        bool on = i <= now.s, five = i % 5 == 0;
        draw_ray(l, CX, CX, five ? 156 : 162, 172, i * 60, five ? 5 : 3, on ? accent() : C_CARD2, LV_OPA_COVER);
    }
}
static void arcs_draw(lv_event_t *e)
{
    lv_layer_t *l = lv_event_get_layer(e);
    int hf = (now.h % 12) * 60 + now.m, mf = now.m * 60 + now.s, sf = now.s;
    draw_arc(l, CX, CX, 168, 9, 0, 360, C_CARD2, LV_OPA_COVER);
    draw_arc(l, CX, CX, 168, 9, 270, 270 + 360 * hf / 720, accent(), LV_OPA_COVER);
    draw_arc(l, CX, CX, 148, 9, 0, 360, C_CARD2, LV_OPA_COVER);
    draw_arc(l, CX, CX, 148, 9, 270, 270 + 360 * mf / 3600, C_TEXT, LV_OPA_COVER);
    draw_arc(l, CX, CX, 128, 6, 0, 360, C_CARD2, LV_OPA_50);
    draw_arc(l, CX, CX, 128, 6, 270, 270 + 360 * sf / 60, accent(), LV_OPA_80);
}
static void info_ring(lv_event_t *e)
{
    lv_layer_t *l = lv_event_get_layer(e);
    int pct = data.steps * 100 / data.steps_goal; if(pct > 100) pct = 100;
    draw_arc(l, CX, CX, 170, 10, 0, 360, C_CARD2, LV_OPA_COVER);
    draw_arc(l, CX, CX, 170, 10, 270, 270 + 360 * pct / 100, accent(), LV_OPA_COVER);
    for(int i = 0; i < 12; i++) draw_ray(l, CX, CX, 150, 162, i * 300, i % 3 ? 3 : 6, C_MUTED, LV_OPA_COVER);
}
static void tick_area(int i, lv_area_t *a)
{
    int s = lv_trigo_sin(i * 6) * 164 / 32768, k = -(lv_trigo_cos(i * 6) * 164 / 32768);
    a->x1 = CX + s - 14; a->x2 = CX + s + 14; a->y1 = CX + k - 14; a->y2 = CX + k + 14;
}
static void hands_draw(lv_event_t *e)
{
    lv_layer_t *l = lv_event_get_layer(e);
    for(int i = 0; i < 60; i++) {
        if(i % 5) draw_ray(l, CX, CX, 170, 172, i * 60, 3, C_CARD2, LV_OPA_COVER);
        else if(i % 15) draw_ray(l, CX, CX, 150, 170, i * 60, 7, C_MUTED, LV_OPA_COVER);
        else draw_ray(l, CX, CX, 140, 168, i * 60, 11, i ? C_TEXT : accent(), LV_OPA_COVER);
    }
}
static void hands_top(lv_event_t *e)
{   /* aiguilles par-dessus les compteurs */
    lv_layer_t *l = lv_event_get_layer(e);
    draw_ray(l, CX, CX, 0, 34, hand_h, 6, C_TEXT, LV_OPA_COVER);
    draw_ray(l, CX, CX, 34, 88, hand_h, 14, C_TEXT, LV_OPA_COVER);
    draw_ray(l, CX, CX, 0, 34, hand_m, 6, C_TEXT, LV_OPA_COVER);
    draw_ray(l, CX, CX, 34, 134, hand_m, 12, C_TEXT, LV_OPA_COVER);
    draw_ray(l, CX, CX, 0, 150, hand_s, 3, accent(), LV_OPA_COVER);
    draw_ray(l, CX, CX, 0, 30, (hand_s + 1800) % 3600, 6, accent(), LV_OPA_COVER);
    draw_arc(l, CX, CX, 9, 9, 0, 360, accent(), LV_OPA_COVER);
}
static void comp_ring(lv_event_t *e)
{   /* jauge autour des compteurs */
    int i = (int)(intptr_t)lv_event_get_user_data(e), pct; const char *ic; char b[12];
    lv_layer_t *l = lv_event_get_layer(e); lv_area_t a = obj_area(lv_event_get_target(e));
    int w = lv_area_get_width(&a), cx = a.x1 + w / 2, cy = a.y1 + w / 2;
    comp_get(cfg.comp[i], &ic, b, sizeof b, &pct);
    if(editing) draw_arc(l, cx, cy, w / 2 - 1, 2, 0, 360, C_MUTED, LV_OPA_COVER);
    else if(pct >= 0) {
        draw_arc(l, cx, cy, w / 2 - 1, 4, 135, 405, C_CARD2, LV_OPA_COVER);
        draw_arc(l, cx, cy, w / 2 - 1, 4, 135, 135 + 270 * pct / 100, accent(), LV_OPA_COVER);
    }
}

/* ---- mise à jour ---- */
static void inval(int a_deg10, int r0, int r1, int pad)
{   /* n'invalide que la zone de l'aiguille : économise la batterie */
    int d = a_deg10 / 10; lv_area_t a;
    int x0 = CX + lv_trigo_sin(d) * r0 / 32768, y0 = CX - lv_trigo_cos(d) * r0 / 32768;
    int x1 = CX + lv_trigo_sin(d) * r1 / 32768, y1 = CX - lv_trigo_cos(d) * r1 / 32768;
    a.x1 = LV_MIN(x0, x1) - pad; a.x2 = LV_MAX(x0, x1) + pad;
    a.y1 = LV_MIN(y0, y1) - pad; a.y2 = LV_MAX(y0, y1) + pad;
    lv_obj_invalidate_area(root, &a);
}
static void comps_update(void)
{
    for(int i = 0; i < ncomp; i++) {
        const char *ic; char b[12]; int pct;
        comp_get(cfg.comp[i], &ic, b, sizeof b, &pct);
        if(lv_strcmp(lv_label_get_text(c_tx[i]), b)) { lv_label_set_text(c_tx[i], b); lv_obj_invalidate(c_box[i]); }
        if(lv_strcmp(lv_label_get_text(c_ic[i]), ic)) lv_label_set_text(c_ic[i], ic);
    }
}
static void face_tick(void)
{
    if(cfg.face == FACE_AIGUILLES) {
        int s = (now.s * 60 + now.ms * 60 / 1000) % 3600, m = now.m * 60 + now.s, h = (now.h % 12) * 300 + now.m * 5;
        if(s != hand_s) { inval(hand_s, -32, 152, 6); hand_s = s; inval(s, -32, 152, 6); }
        if(m != hand_m) { inval(hand_m, 0, 136, 9); hand_m = m; inval(m, 0, 136, 9); }
        if(h != hand_h) { inval(hand_h, 0, 90, 10); hand_h = h; inval(h, 0, 90, 10); }
    }
    if(now.s == last_s) return;
    if(cfg.face == FACE_MERIDIEN) {
        lv_area_t a;
        if(now.s == (last_s + 1) % 60 && now.s) { tick_area(now.s, &a); lv_obj_invalidate_area(root, &a); }
        else lv_obj_invalidate(art);
    }
    else if(cfg.face == FACE_ARCS) lv_obj_invalidate(art);
    last_s = now.s;
    comps_update();
    if(now.m == last_m) return;
    last_m = now.m;
    if(cfg.face == FACE_INFO) lv_obj_invalidate(art);
    if(l_h) { lv_label_set_text_fmt(l_h, "%02d", disp_h()); lv_label_set_text_fmt(l_m, "%02d", now.m); }
    if(l_date) {
        if(cfg.face == FACE_AIGUILLES || cfg.face == FACE_ARCS) lv_label_set_text_fmt(l_date, "%s %d", jours3[now.wday], now.mday);
        else lv_label_set_text_fmt(l_date, "%s %d %s", cfg.face == FACE_COLONNE ? jours3[now.wday] : jours[now.wday], now.mday, mois[now.mon]);
    }
}

/* ---- construction ---- */
static void make_comp(int i, int x, int y, int d)
{
    c_box[i] = box(root, d, d); lv_obj_set_pos(c_box[i], x - d / 2, y - d / 2);
    lv_obj_add_event_cb(c_box[i], comp_ring, LV_EVENT_DRAW_MAIN, (void *)(intptr_t)i);
    c_ic[i] = text(c_box[i], &ic24, accent(), ""); lv_obj_align(c_ic[i], LV_ALIGN_CENTER, 0, -14);
    c_tx[i] = text(c_box[i], &f22, C_TEXT, "");    lv_obj_align(c_tx[i], LV_ALIGN_CENTER, 0, 13);
}
static void build(lv_obj_t *p)
{
    root = p; l_h = l_m = l_date = NULL; last_s = last_m = -1; hand_h = hand_m = hand_s = 0;
    art = box(p, SCR, SCR);
    switch(cfg.face) {
    case FACE_MERIDIEN:
        lv_obj_add_event_cb(art, ring_draw, LV_EVENT_DRAW_MAIN, NULL);
        l_h = text(p, &f104, C_TEXT, ""); l_m = text(p, &f104, accent(), "");
        lv_obj_set_width(l_h, 134); lv_obj_set_width(l_m, 134);
        lv_obj_align(l_h, LV_ALIGN_CENTER, -66, -18); lv_obj_align(l_m, LV_ALIGN_CENTER, 66, -18);
        l_date = text(p, &f22, C_MUTED, ""); lv_obj_align(l_date, LV_ALIGN_CENTER, 0, -92);
        make_comp(0, 98, 250, 70); make_comp(1, 180, 278, 70); make_comp(2, 262, 250, 70);
        break;
    case FACE_AIGUILLES:
        lv_obj_add_event_cb(art, hands_draw, LV_EVENT_DRAW_MAIN, NULL);
        l_date = text(p, &f22, C_MUTED, ""); lv_obj_align(l_date, LV_ALIGN_CENTER, 0, -76);
        make_comp(0, 96, 180, 74); make_comp(1, 264, 180, 74); make_comp(2, 180, 264, 74);
        { lv_obj_t *top = box(p, SCR, SCR); lv_obj_add_event_cb(top, hands_top, LV_EVENT_DRAW_MAIN, NULL); }
        break;
    case FACE_INFO:
        lv_obj_add_event_cb(art, info_ring, LV_EVENT_DRAW_MAIN, NULL);
        l_date = text(p, &f22, C_MUTED, ""); lv_obj_align(l_date, LV_ALIGN_CENTER, 0, -96);
        l_h = text(p, &f104, C_TEXT, ""); l_m = text(p, &f104, accent(), "");
        lv_obj_set_width(l_h, 132); lv_obj_set_width(l_m, 132);
        lv_obj_align(l_h, LV_ALIGN_CENTER, -66, -16); lv_obj_align(l_m, LV_ALIGN_CENTER, 66, -16);
        make_comp(0, 96, 248, 72); make_comp(1, 180, 276, 72); make_comp(2, 264, 248, 72);
        break;
    case FACE_MINIMAL:
        l_h = text(p, &f150, C_TEXT, ""); l_m = text(p, &f150, accent(), "");
        lv_obj_set_width(l_h, 210); lv_obj_set_width(l_m, 210);
        lv_obj_align(l_h, LV_ALIGN_CENTER, 0, -66); lv_obj_align(l_m, LV_ALIGN_CENTER, 0, 66);
        l_date = text(p, &f18, C_MUTED, ""); lv_obj_align(l_date, LV_ALIGN_BOTTOM_MID, 0, -30);
        break;
    case FACE_ARCS: {
        lv_obj_add_event_cb(art, arcs_draw, LV_EVENT_DRAW_MAIN, NULL);
        l_h = text(p, &f56, C_TEXT, ""); l_m = text(p, &f56, accent(), "");
        lv_obj_t *col = text(p, &f56, C_MUTED, ":"); lv_obj_align(col, LV_ALIGN_CENTER, 0, -5);
        lv_obj_set_width(l_h, 72); lv_obj_set_width(l_m, 72);
        lv_obj_set_style_text_align(l_h, LV_TEXT_ALIGN_RIGHT, 0); lv_obj_set_style_text_align(l_m, LV_TEXT_ALIGN_LEFT, 0);
        lv_obj_align(l_h, LV_ALIGN_CENTER, -40, 0); lv_obj_align(l_m, LV_ALIGN_CENTER, 40, 0);
        l_date = text(p, &f18, C_MUTED, ""); lv_obj_align(l_date, LV_ALIGN_CENTER, 0, 52);
        break; }
    default:
        l_h = text(p, &f150, C_TEXT, ""); l_m = text(p, &f150, accent(), "");
        lv_obj_set_width(l_h, 190); lv_obj_set_width(l_m, 190);
        lv_obj_align(l_h, LV_ALIGN_CENTER, -46, -62); lv_obj_align(l_m, LV_ALIGN_CENTER, -46, 62);
        make_comp(0, 268, 104, 70); make_comp(1, 296, 180, 70); make_comp(2, 268, 256, 70);
    }
    ncomp = (cfg.face == FACE_MINIMAL || cfg.face == FACE_ARCS) ? 0 : 3;
    page_tick(p, face_tick, 50);
}
void page_face(lv_obj_t *p) { editing = false; build(p); }

/* ---- éditeur ---- */
static void rebuild(void) { cfg_changed(); go(page_style, FROM_NONE); }
static void dot_cb(lv_event_t *e) { cfg.accent = (int)(intptr_t)lv_event_get_user_data(e); port_vibrate(15); rebuild(); }
static void comp_cb(lv_event_t *e)
{
    int i = (int)(intptr_t)lv_event_get_user_data(e);
    cfg.comp[i] = (cfg.comp[i] + 1) % COMPS; port_vibrate(15); cfg_changed();
    comps_update(); lv_obj_invalidate(c_box[i]);
}
static void done_cb(lv_event_t *e) { (void)e; go(page_face, FROM_NONE); }
bool style_swipe(lv_dir_t d)
{
    if(d != LV_DIR_LEFT && d != LV_DIR_RIGHT) return false;
    cfg.face = (cfg.face + (d == LV_DIR_LEFT ? 1 : FACES - 1)) % FACES;
    cfg_changed(); go(page_style, d == LV_DIR_LEFT ? FROM_RIGHT : FROM_LEFT);
    return true;
}
void page_style(lv_obj_t *p)
{
    editing = true;
    build(p);
    for(int i = 0; i < ncomp; i++) {
        lv_obj_add_flag(c_box[i], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(c_box[i], comp_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }
    /* les 8 couleurs suivent le bas de l'écran */
    for(int i = 0; i < ACCENTS; i++) {
        int a = 90 + (int)((3.5f - i) * 13), sel = i == cfg.accent, d = sel ? 30 : 24;
        lv_obj_t *o = box(p, d, d);
        lv_obj_set_pos(o, CX + lv_trigo_cos(a) * 160 / 32768 - d / 2, CX + lv_trigo_sin(a) * 160 / 32768 - d / 2);
        lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0); lv_obj_set_style_bg_color(o, lv_color_hex(accent_hex[i]), 0);
        lv_obj_set_style_outline_width(o, sel ? 3 : 6, 0); lv_obj_set_style_outline_pad(o, sel ? 3 : 0, 0);
        lv_obj_set_style_outline_color(o, sel ? C_TEXT : C_BG, 0);
        lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_ext_click_area(o, 6);
        lv_obj_add_event_cb(o, dot_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }
    lv_obj_t *ok = round_btn(p, I_CHECK, 48, C_TEXT, C_INK, done_cb, NULL);
    lv_obj_align(ok, LV_ALIGN_TOP_MID, 0, 6);
}
