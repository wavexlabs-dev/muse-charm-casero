#include "gadget.h"
#include "cody_art.h"

GADGET_MANIFEST("{\"api\":\"1.2\",\"name\":\"enfoque-con-cody\",\"title\":\"Enfoque con Cody\",\"icon\":\"timer\",\"color\":\"pink\",\"requires\":[\"touch\"]}");

enum phase { READY, RUNNING, PAUSED, COMPLETE };
enum motion { IDLE, WORKING, HAPPY };
enum { PULSE = 1, FOCUS_MS = 25 * 60000, REST_MS = 5 * 60000 };
enum { BLACK = 0x000000, CREAM = 0xF8EFDF, ROSE = 0xF0A3B6, MINT = 0xA8D8B5,
       CLAY = 0xC7BFB6, TRACK = 0x392F34, INK = 0x201A1D };

static enum phase phase;
static int rest;
static uint32_t bank_ms, started_ms, pose_started;
static int shown_second, shown_width, shown_frame;
static int title, phase_label, clock_label, footnote;
static int progress, track_width, avatar, avatar_scale;
static int primary, primary_label, reset, reset_label, close_button, close_label;
static uint16_t sprite[128 * 128];
static int timer_ok;

static uint32_t duration(void) { return rest ? REST_MS : FOCUS_MS; }

static uint32_t remaining(uint32_t now)
{
    if (phase != RUNNING) return bank_ms;
    uint32_t elapsed = now - started_ms;
    return elapsed < bank_ms ? bank_ms - elapsed : 0;
}

static int label(int parent, int font, int color, const char *text)
{
    int obj = ui_create(W_LABEL, parent);
    ui_set(obj, P_TEXT_FONT, font);
    ui_set(obj, P_TEXT_COLOR, color);
    ui_set(obj, P_CLICKABLE, 0);
    ui_set_text(obj, P_TEXT, text);
    return obj;
}

static int box(int parent, int type, int width, int height, int color, int radius)
{
    int obj = ui_create(type, parent);
    ui_set(obj, P_WIDTH, width);
    ui_set(obj, P_HEIGHT, height);
    ui_set(obj, P_BG_COLOR, color);
    ui_set(obj, P_BG_OPA, 255);
    ui_set(obj, P_RADIUS, radius);
    ui_set(obj, P_PAD_ALL, 0);
    ui_set(obj, P_BORDER_WIDTH, 0);
    ui_set(obj, P_SHADOW_WIDTH, 0);
    ui_set(obj, P_SCROLLABLE, 0);
    return obj;
}

static int button(int *caption, int width, int height, int bg, int fg, int font, const char *text)
{
    int obj = box(UI_ROOT, W_BUTTON, width, height, bg, height / 2);
    *caption = label(obj, font, fg, text);
    ui_align(*caption, ALIGN_CENTER, 0, 0);
    ui_on(obj, UI_CLICKED);
    return obj;
}

static void show_clock(uint32_t ms)
{
    int seconds = (int)((ms + 999u) / 1000u);
    if (seconds != shown_second) {
        int m = seconds / 60, s = seconds % 60;
        char text[6] = {'0' + m / 10, '0' + m % 10, ':', '0' + s / 10, '0' + s % 10, 0};
        ui_set_text(clock_label, P_TEXT, text);
        shown_second = seconds;
    }
    int width = (int)((uint32_t)track_width * ms / duration());
    if (width != shown_width) {
        ui_set(progress, P_HIDDEN, width == 0);
        if (width) ui_set(progress, P_WIDTH, width);
        shown_width = width;
    }
}

static void draw_cody(uint32_t now)
{
    enum motion motion = phase == COMPLETE ? HAPPY : phase == RUNNING && !rest ? WORKING : IDLE;
    int delay = motion == IDLE ? 290 : 175;
    int frame = (int)(((now - pose_started) / (uint32_t)delay) % 6);
    if (phase == PAUSED) frame = 0;
    int key = motion * 6 + frame;
    if (shown_frame == key) return;
    shown_frame = key;
    const uint8_t *src = cody_frames[motion][frame];
    int side = avatar_scale * 64;
    for (int y = 0; y < side; ++y) {
        const uint8_t *row = src + (y / avatar_scale) * 64;
        for (int x = 0; x < side; ++x)
            sprite[y * side + x] = cody_colors[row[x / avatar_scale]];
    }
    cv_pixels(avatar, 0, 0, side, side, sprite, side * side * 2);
}

static void render_phase(uint32_t now)
{
    const char *name = rest ? "Descanso" : "Enfoque";
    const char *action = "Empezar";
    const char *note = "Después, 5 min de descanso";
    if (phase == RUNNING) {
        action = "Pausar";
        if (rest) note = "Tiempo para estirarte";
    } else if (phase == PAUSED) {
        name = rest ? "Descanso en pausa" : "Enfoque en pausa";
        action = "Continuar";
    } else if (phase == COMPLETE) {
        name = rest ? "Descanso completo" : "Bloque completo";
        action = rest ? "Otro bloque de 25 min" : "Descansar 5 min";
        note = rest ? "Cody está listo" : "Bien hecho";
    } else if (rest) {
        action = "Empezar descanso";
        note = "Después, 25 min de enfoque";
    }
    int accent = rest ? MINT : ROSE;
    ui_set_text(phase_label, P_TEXT, name);
    ui_set(phase_label, P_TEXT_COLOR, accent);
    ui_set(primary, P_BG_COLOR, accent);
    ui_set(progress, P_BG_COLOR, accent);
    ui_set_text(primary_label, P_TEXT, action);
    ui_set_text(footnote, P_TEXT, note);
    ui_set(reset, P_HIDDEN, phase != PAUSED);
    ui_set(footnote, P_HIDDEN, phase == PAUSED);
    sys_keep_awake(phase == RUNNING);
    pose_started = now;
    show_clock(remaining(now));
    draw_cody(now);
}

static void tick(uint32_t now)
{
    uint32_t ms = remaining(now);
    if (phase == RUNNING && !ms) {
        phase = COMPLETE;
        bank_ms = 0;
        render_phase(now);
        return;
    }
    show_clock(ms);
    draw_cody(now);
}

static void toggle(uint32_t now)
{
    if (phase == RUNNING) {
        bank_ms = remaining(now);
        phase = bank_ms ? PAUSED : COMPLETE;
    } else {
        if (phase == COMPLETE) {
            rest = !rest;
            bank_ms = duration();
        }
        started_ms = now;
        phase = RUNNING;
    }
    render_phase(now);
}

GADGET_EXPORT(on_start) void on_start(void)
{
    int width = sys_info(INFO_SCREEN_WIDTH), height = sys_info(INFO_SCREEN_HEIGHT);
    int inset = sys_info(INFO_SAFE_INSET);
    int usable_w = width - 2 * inset, usable_h = height - 2 * inset;
    int controls = usable_w * 76 / 100;
    avatar_scale = usable_h >= 365 && usable_w >= 300 ? 2 : 1;
    ui_set(UI_ROOT, P_BG_COLOR, BLACK);
    ui_set(UI_ROOT, P_BG_OPA, 255);
    ui_set(UI_ROOT, P_SCROLLABLE, 0);
    close_button = button(&close_label, 58, 42, BLACK, CLAY, FONT_16, "Salir");
    ui_align(close_button, ALIGN_TOP_RIGHT, -(inset + 12), inset + 8);
    title = label(UI_ROOT, FONT_20, CREAM, "Enfoque con Cody");
    ui_align(title, ALIGN_TOP_LEFT, inset + 24, inset + 20);
    avatar = ui_create(W_CANVAS, UI_ROOT);
    ui_set(avatar, P_WIDTH, 64 * avatar_scale);
    ui_set(avatar, P_HEIGHT, 64 * avatar_scale);
    ui_set(avatar, P_CLICKABLE, 0);
    ui_align(avatar, ALIGN_CENTER, 0, -usable_h * 22 / 100);
    phase_label = label(UI_ROOT, FONT_20, ROSE, "");
    ui_align(phase_label, ALIGN_CENTER, 0, -usable_h * 2 / 100);
    clock_label = label(UI_ROOT, FONT_48, CREAM, "");
    ui_align(clock_label, ALIGN_CENTER, 0, usable_h * 8 / 100);
    track_width = controls;
    int track = box(UI_ROOT, W_OBJ, track_width, 5, TRACK, 2);
    ui_align(track, ALIGN_CENTER, 0, usable_h * 19 / 100);
    ui_set(track, P_CLICKABLE, 0);
    progress = box(track, W_OBJ, track_width, 5, ROSE, 2);
    ui_align(progress, ALIGN_LEFT_MID, 0, 0);
    ui_set(progress, P_CLICKABLE, 0);
    primary = button(&primary_label, controls, usable_h >= 365 ? 54 : 42, ROSE, INK, FONT_20, "Empezar");
    ui_align(primary, ALIGN_CENTER, 0, usable_h * 31 / 100);
    reset = button(&reset_label, controls, 40, BLACK, CLAY, FONT_16, "Reiniciar bloque");
    ui_align(reset, ALIGN_CENTER, 0, usable_h * 43 / 100);
    footnote = label(UI_ROOT, FONT_16, CLAY, "");
    ui_align(footnote, ALIGN_CENTER, 0, usable_h * 43 / 100);
    rest = 0;
    phase = READY;
    bank_ms = duration();
    shown_second = shown_width = shown_frame = -1;
    render_phase((uint32_t)sys_millis());
    timer_ok = sys_timer(PULSE, 175, 1) >= 0;
    if (!timer_ok) {
        ui_set(primary, P_DISABLED, 1);
        ui_set_text(footnote, P_TEXT, "Cierra y vuelve a abrir");
    }
}

GADGET_EXPORT(on_event) void on_event(int32_t type, int32_t a, int32_t b)
{
    uint32_t now = (uint32_t)sys_millis();
    if (type == EV_TIMER && a == PULSE) tick(now);
    if (type != EV_UI || b != UI_CLICKED) return;
    if (a == close_button) sys_exit();
    else if (a == primary && timer_ok) toggle(now);
    else if (a == reset && phase == PAUSED) {
        phase = READY;
        bank_ms = duration();
        render_phase(now);
    }
}

GADGET_EXPORT(on_stop) void on_stop(int32_t reason)
{
    (void)reason;
    sys_timer_stop(PULSE);
    sys_keep_awake(0);
}
