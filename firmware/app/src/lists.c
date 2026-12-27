/* Listes adaptées à l'écran rond : les cartes se resserrent vers les bords. */
#include "ui.h"

static void fit(lv_obj_t *list)
{
    int n = lv_obj_get_child_count(list);
    for(int i = 0; i < n; i++) {
        lv_obj_t *c = lv_obj_get_child(list, i); lv_area_t a = obj_area(c);
        if(lv_obj_get_style_radius(c, 0) == LV_RADIUS_CIRCLE) continue;   /* bouton rond */
        int half = lv_area_get_height(&a) / 2, dy = LV_ABS((a.y1 + a.y2) / 2 - obj_area(list).y1 - CX);
        int edge = dy + half * 6 / 10, r = 174; if(edge > 150) edge = 150;
        int32_t w = 2 * lv_sqrt32(r * r - edge * edge);
        if(w > 312) w = 312;
        if(w < 190) w = 190;
        if(LV_ABS(w - lv_obj_get_width(c)) > 1) lv_obj_set_width(c, w);
        lv_obj_set_style_opa(c, dy > 150 ? LV_OPA_50 : LV_OPA_COVER, 0);
    }
}
static void scroll_cb(lv_event_t *e) { fit(lv_event_get_target(e)); }
static lv_obj_t *make_list(lv_obj_t *p, int pad)
{
    lv_obj_t *l = box(p, SCR, SCR);
    lv_obj_add_flag(l, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_scroll_dir(l, LV_DIR_VER);
    lv_obj_set_scroll_snap_y(l, LV_SCROLL_SNAP_CENTER);
    lv_obj_set_scrollbar_mode(l, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_flex_flow(l, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(l, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(l, 10, 0); lv_obj_set_style_pad_ver(l, pad, 0);
    lv_obj_add_event_cb(l, scroll_cb, LV_EVENT_SCROLL, NULL);
    return l;
}
static lv_obj_t *card(lv_obj_t *l, int h)
{
    lv_obj_t *c = box(l, 300, h);
    lv_obj_set_style_bg_color(c, C_CARD, 0); lv_obj_set_style_bg_opa(c, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(c, 38, 0);
    lv_obj_add_flag(c, LV_OBJ_FLAG_CLICKABLE);
    return c;
}
static void open_page(lv_event_t *e) { go((page_fn)lv_event_get_user_data(e), FROM_RIGHT); }

/* ---------- widgets ---------- */
static lv_obj_t *w_steps, *w_bar, *w_hr, *w_graph, *w_timer, *w_play, *w_song;
static bool playing; static int song;
static const char *songs[] = {"Piste 1", "Piste 2", "Piste 3"};

static void graph_draw(lv_event_t *e)
{   /* courbe des 60 dernières secondes */
    lv_layer_t *l = lv_event_get_layer(e); lv_area_t a = obj_area(lv_event_get_target(e));
    int w = lv_area_get_width(&a), h = lv_area_get_height(&a), lo = 300, hi = 0;
    for(int i = 0; i < HR_HIST; i++) { lo = LV_MIN(lo, hr_hist[i]); hi = LV_MAX(hi, hr_hist[i]); }
    if(hi - lo < 20) { int m = (hi + lo) / 2; lo = m - 10; hi = m + 10; }
    lv_draw_line_dsc_t d; lv_draw_line_dsc_init(&d);
    d.color = accent(); d.width = 4; d.round_start = d.round_end = 1;
    for(int i = 3; i < HR_HIST; i += 3) {
        d.p1.x = a.x1 + 3 + (i - 3) * (w - 6) / 57; d.p1.y = a.y2 - 3 - (hr_hist[i - 3] - lo) * (h - 6) / (hi - lo);
        d.p2.x = a.x1 + 3 + i * (w - 6) / 57;       d.p2.y = a.y2 - 3 - (hr_hist[i] - lo) * (h - 6) / (hi - lo);
        lv_draw_line(l, &d);
    }
}
lv_obj_t *hr_graph(lv_obj_t *par, int w, int h)
{
    lv_obj_t *g = box(par, w, h); lv_obj_add_event_cb(g, graph_draw, LV_EVENT_DRAW_MAIN, NULL); return g;
}
static void set_text(lv_obj_t *l, const char *s) { if(lv_strcmp(lv_label_get_text(l), s)) lv_label_set_text(l, s); }
static void widgets_tick(void)
{
    char b[32];
    lv_snprintf(b, sizeof b, "%d", data.steps); set_text(w_steps, b);
    lv_obj_set_width(w_bar, LV_MIN(100, data.steps * 100 / data.steps_goal) * 200 / 100);
    lv_snprintf(b, sizeof b, "%d", data.hr); set_text(w_hr, b); lv_obj_invalidate(w_graph);
    if(timer_active()) lv_snprintf(b, sizeof b, "%d:%02d", (timer_left() + 999) / 60000, (timer_left() + 999) / 1000 % 60);
    else lv_snprintf(b, sizeof b, "Minuteur");
    set_text(w_timer, b);
}
static void preset(lv_event_t *e) { timer_start((int)(intptr_t)lv_event_get_user_data(e) * 60); port_vibrate(20); widgets_tick(); }
static void music(lv_event_t *e)
{
    int k = (int)(intptr_t)lv_event_get_user_data(e);
    if(k == 0) playing = !playing; else song = (song + 3 + k) % 3;
    set_text(lv_obj_get_child(w_play, 0), playing ? I_PAUSE : I_PLAY); set_text(w_song, songs[song]);
}
void page_widgets(lv_obj_t *p)
{
    lv_obj_t *l = make_list(p, 105), *c, *o; char b[40];

    c = card(l, 150); lv_obj_add_event_cb(c, open_page, LV_EVENT_CLICKED, (void *)page_activity);
    w_steps = text(c, &f56, C_TEXT, "0"); lv_obj_align(w_steps, LV_ALIGN_CENTER, 0, -28);
    lv_snprintf(b, sizeof b, "pas sur %d", data.steps_goal);
    lv_obj_align(text(c, &f18, C_MUTED, b), LV_ALIGN_CENTER, 0, 14);
    o = box(c, 200, 10); lv_obj_align(o, LV_ALIGN_CENTER, 0, 44);
    lv_obj_set_style_radius(o, 5, 0); lv_obj_set_style_bg_color(o, C_CARD2, 0); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
    w_bar = box(o, 0, 10); lv_obj_set_style_radius(w_bar, 5, 0);
    lv_obj_set_style_bg_color(w_bar, accent(), 0); lv_obj_set_style_bg_opa(w_bar, LV_OPA_COVER, 0);

    c = card(l, 150); lv_obj_add_event_cb(c, open_page, LV_EVENT_CLICKED, (void *)page_heart);
    w_hr = text(c, &f56, C_TEXT, "0"); lv_obj_align(w_hr, LV_ALIGN_CENTER, -72, -8);
    lv_obj_align(text(c, &f18, C_MUTED, "bpm"), LV_ALIGN_CENTER, -72, 36);
    w_graph = hr_graph(c, 132, 76); lv_obj_align(w_graph, LV_ALIGN_CENTER, 56, 0);

    c = card(l, 150); lv_obj_add_event_cb(c, open_page, LV_EVENT_CLICKED, (void *)page_weather);
    lv_obj_align(text(c, &ic32, accent(), sky_icon(data.sky)), LV_ALIGN_CENTER, -62, -22);
    lv_snprintf(b, sizeof b, "%d°", data.temp);
    lv_obj_align(text(c, &f56, C_TEXT, b), LV_ALIGN_CENTER, 24, -22);
    lv_snprintf(b, sizeof b, "max. %d°   min. %d°", data.temp_hi, data.temp_lo);
    lv_obj_align(text(c, &f18, C_MUTED, b), LV_ALIGN_CENTER, 0, 32);

    c = card(l, 150);
    w_timer = text(c, &f30, C_TEXT, ""); lv_obj_align(w_timer, LV_ALIGN_CENTER, 0, -42);
    static const int mn[3] = {1, 5, 10};
    for(int i = 0; i < 3; i++) {
        lv_snprintf(b, sizeof b, "%d", mn[i]);
        o = round_btn(c, "", 64, i == 1 ? accent() : C_CARD2, C_TEXT, preset, (void *)(intptr_t)mn[i]);
        lv_obj_align(o, LV_ALIGN_CENTER, (i - 1) * 78, 22);
        lv_obj_t *t = lv_obj_get_child(o, 0); lv_label_set_text(t, b);
        lv_obj_set_style_text_font(t, &f30, 0); lv_obj_set_style_text_color(t, i == 1 ? C_INK : C_TEXT, 0);
    }

    c = card(l, 150);
    w_song = text(c, &f30, C_TEXT, songs[song]); lv_obj_align(w_song, LV_ALIGN_CENTER, 0, -42);
    lv_obj_align(round_btn(c, I_PREV, 56, C_CARD2, C_TEXT, music, (void *)(intptr_t)-1), LV_ALIGN_CENTER, -76, 22);
    w_play = round_btn(c, playing ? I_PAUSE : I_PLAY, 68, accent(), C_INK, music, 0); lv_obj_align(w_play, LV_ALIGN_CENTER, 0, 22);
    lv_obj_align(round_btn(c, I_NEXT, 56, C_CARD2, C_TEXT, music, (void *)(intptr_t)1), LV_ALIGN_CENTER, 76, 22);

    lv_obj_update_layout(l); fit(l);
    page_tick(p, widgets_tick, 500);
}

/* ---------- notifications ---------- */
static void expand(lv_event_t *e)
{   /* toucher : lire le message en entier */
    lv_obj_t *c = lv_event_get_target(e), *b = lv_obj_get_child(c, 2);
    bool open = lv_obj_get_height(c) > 130;
    lv_label_set_long_mode(b, open ? LV_LABEL_LONG_MODE_DOTS : LV_LABEL_LONG_MODE_WRAP);
    lv_obj_set_height(b, open ? 24 : LV_SIZE_CONTENT);
    if(!open) lv_obj_set_width(c, 290);                 /* largeur au centre de l'écran */
    lv_obj_update_layout(c);
    lv_obj_set_height(c, open ? 118 : 94 + lv_obj_get_height(b));
    lv_obj_update_layout(c); lv_obj_scroll_to_view(c, LV_ANIM_ON);
}
bool notif_swipe(lv_obj_t *page, lv_point_t at)
{   /* glisser vers la gauche : effacer la carte sous le doigt */
    lv_obj_t *o = lv_indev_search_obj(page, &at);
    int i = o ? (int)(intptr_t)lv_obj_get_user_data(o) : 0;
    if(!i) return false;
    notif_remove(i - 1); port_vibrate(15); go(page_notifs, FROM_NONE);
    return true;
}
static void clear_all(lv_event_t *e) { (void)e; notif_n = 0; port_vibrate(20); go(page_notifs, FROM_NONE); }
void page_notifs(lv_obj_t *p)
{
    if(!notif_n) {
        lv_obj_align(text(p, &ic32, accent(), I_CHECK), LV_ALIGN_CENTER, 0, -34);
        lv_obj_align(text(p, &f30, C_TEXT, "Tout est lu"), LV_ALIGN_CENTER, 0, 8);
        lv_obj_align(text(p, &f18, C_MUTED, "Aucune notification"), LV_ALIGN_CENTER, 0, 42);
        return;
    }
    lv_obj_t *l = make_list(p, 121);
    for(int i = 0; i < notif_n; i++) {
        notif_t *n = &notifs[i]; char b[48];
        lv_obj_t *c = card(l, 118);
        lv_obj_add_event_cb(c, expand, LV_EVENT_CLICKED, NULL);
        lv_obj_set_user_data(c, (void *)(intptr_t)(i + 1));
        if(n->count > 1) lv_snprintf(b, sizeof b, "%s, %d nouveaux", n->app, n->count);
        else lv_snprintf(b, sizeof b, "%s, %02d:%02d", n->app, n->h, n->m);
        lv_obj_t *t[3] = { text(c, &f18, accent(), b), text(c, &f22, C_TEXT, n->title), text(c, &f18, C_MUTED, n->body) };
        static const int y[3] = {16, 41, 73};
        for(int k = 0; k < 3; k++) {
            lv_obj_set_width(t[k], lv_pct(82)); lv_obj_set_height(t[k], k == 1 ? 28 : 24);
            lv_label_set_long_mode(t[k], LV_LABEL_LONG_MODE_DOTS); lv_obj_align(t[k], LV_ALIGN_TOP_MID, 0, y[k]);
        }
    }
    lv_obj_t *x = round_btn(l, I_TRASH, 60, C_CARD2, C_TEXT, clear_all, NULL);
    (void)x;
    lv_obj_update_layout(l);
    fit(l);
}
