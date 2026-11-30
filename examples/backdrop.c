/* Window backdrops: the platform's window, sidebar and popover materials, a
 * blur that follows focus, one that stays when unfocused, and a translucent
 * background. Press 1-7 or click a button to switch. CUI_BACKDROP=... picks
 * one at startup (window, sidebar, popover, blur, blur-always, translucent,
 * none; the Windows names mica, mica-alt, acrylic, acrylic-legacy and
 * transparent are accepted too).
 *
 * Translucent and Blur (always) use a per-pixel layered window. Windows draws
 * no system title bar, border or shadow for such a window, so the example
 * draws its own title bar with custom_title_bar and cui_title_bar. Pass
 * --system-frame to keep the system title bar instead: the layered modes then
 * have no title bar at all, which the example says on screen. */
#include <cui/cui.h>
#include <cui/cui_app.h>

#include <stdlib.h>
#include <string.h>

static const char *cui__backdrop_name(cui_window_backdrop backdrop) {
    switch (backdrop) {
    case CUI_BACKDROP_WINDOW: return "Window";
    case CUI_BACKDROP_SIDEBAR: return "Sidebar";
    case CUI_BACKDROP_POPOVER: return "Popover";
    case CUI_BACKDROP_BLUR: return "Blur";
    case CUI_BACKDROP_BLUR_ALWAYS: return "Blur (always)";
    case CUI_BACKDROP_TRANSLUCENT: return "Translucent";
    default: return "Opaque";
    }
}

static bool cui__layered_backdrop(cui_window_backdrop backdrop) {
    return backdrop == CUI_BACKDROP_TRANSLUCENT || backdrop == CUI_BACKDROP_BLUR_ALWAYS;
}

static cui_window_backdrop cui__backdrop_from_env(void) {
    const char *v = getenv("CUI_BACKDROP");
    if (!v) return CUI_BACKDROP_WINDOW;
    if (!strcmp(v, "window") || !strcmp(v, "mica")) return CUI_BACKDROP_WINDOW;
    if (!strcmp(v, "sidebar") || !strcmp(v, "mica-alt")) return CUI_BACKDROP_SIDEBAR;
    if (!strcmp(v, "popover") || !strcmp(v, "acrylic")) return CUI_BACKDROP_POPOVER;
    if (!strcmp(v, "blur")) return CUI_BACKDROP_BLUR;
    if (!strcmp(v, "blur-always") || !strcmp(v, "acrylic-legacy")) return CUI_BACKDROP_BLUR_ALWAYS;
    if (!strcmp(v, "translucent") || !strcmp(v, "transparent")) return CUI_BACKDROP_TRANSLUCENT;
    if (!strcmp(v, "none")) return CUI_BACKDROP_NONE;
    return CUI_BACKDROP_WINDOW;
}

int main(int argc, char **argv) {
    bool system_frame = false;
    for (int i = 1; i < argc; i++)
        if (!strcmp(argv[i], "--system-frame")) system_frame = true;
    cui_window_backdrop current = cui__backdrop_from_env();
    cui_app *app = cui_app_create(&(cui_app_desc){
        .title = "CUI backdrop",
        .width = 540,
        .height = 460,
        .backdrop = current,
        .opacity = 191,
        .follow_system_theme = true,
        .custom_title_bar = !system_frame,
    });
    if (!app) return 1;
    current = cui_app_backdrop(app);   /* the mode in use if the platform fell back */
    float opacity = 191;
    while (cui_app_frame(app)) {
        cui_ctx *ui = cui_app_ui(app);
        cui_window_backdrop next = current;
        if (cui_key_pressed(ui, CUI_KEY_1)) next = CUI_BACKDROP_WINDOW;
        if (cui_key_pressed(ui, CUI_KEY_2)) next = CUI_BACKDROP_SIDEBAR;
        if (cui_key_pressed(ui, CUI_KEY_3)) next = CUI_BACKDROP_POPOVER;
        if (cui_key_pressed(ui, CUI_KEY_4)) next = CUI_BACKDROP_TRANSLUCENT;
        if (cui_key_pressed(ui, CUI_KEY_5)) next = CUI_BACKDROP_NONE;
        if (cui_key_pressed(ui, CUI_KEY_6)) next = CUI_BACKDROP_BLUR_ALWAYS;
        if (cui_key_pressed(ui, CUI_KEY_7)) next = CUI_BACKDROP_BLUR;

        cui_column(ui, .width = CUI_FILL, .height = CUI_FILL) {
            if (!system_frame) {
                cui_title_bar(ui, "title", .icon = CUI_ICON_SQUARE_TERMINAL, .title = "CUI backdrop") {
                    cui_spacer(ui);
                }
            }
            cui_column(ui, .pad = 24, .gap = 12, .width = CUI_FILL) {
                cui_heading(ui, "Window backdrop", 2);
                cui_secondary(ui, "The platform material shows through the window's background.");
                cui_row(ui, .gap = 8) {
                    if (cui_button(ui, "Window")) next = CUI_BACKDROP_WINDOW;
                    if (cui_button(ui, "Sidebar")) next = CUI_BACKDROP_SIDEBAR;
                    if (cui_button(ui, "Popover")) next = CUI_BACKDROP_POPOVER;
                }
                cui_row(ui, .gap = 8) {
                    if (cui_button(ui, "Blur")) next = CUI_BACKDROP_BLUR;
                    if (cui_button(ui, "Blur (always)")) next = CUI_BACKDROP_BLUR_ALWAYS;
                    if (cui_button(ui, "Translucent")) next = CUI_BACKDROP_TRANSLUCENT;
                }
                if (cui_button(ui, "Opaque")) next = CUI_BACKDROP_NONE;
                if (next != current) {
                    current = next;
                    if (!cui_app_set_backdrop(app, current)) current = cui_app_backdrop(app);
                }
                cui_textf(ui, "Current: %s (press 1-7)", cui__backdrop_name(current));
                if (current == CUI_BACKDROP_TRANSLUCENT) {
                    cui_slider(ui, "Opacity", &opacity, 0, 255, .format = "%.0f");
                    cui_app_set_opacity(app, (uint8_t)opacity);
                }
                if (cui__layered_backdrop(current)) {
                    cui_secondary(ui, system_frame
                        ? "This mode uses a layered window: Windows draws no title bar or shadow for it. Restart without --system-frame to draw one with cui_title_bar."
                        : "This mode uses a layered window: Windows draws no system title bar or shadow, so this app draws the bar with cui_title_bar.");
                }
                cui_secondary(ui, "A backend without the material keeps the window opaque.");
            }
        }
    }
    cui_app_destroy(app);
    return 0;
}
