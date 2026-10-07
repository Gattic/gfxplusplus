#include <Frontend/GItems/GPanel.h>
#include <Frontend/Graphics/graphics.h>
#include <cstdio>

class TestPanel : public GPanel {
public:
    TestPanel() : GPanel("ownership smoke", 32, 32) {}
    void onStart() override {}
};
class Callback {
public:
    int count = 0;
    void increment() { ++count; }
};
int main(int argc, char**) {
    TestPanel panel;
    GfxEvent event = {};
    EventTracker* first = panel.processEvents(nullptr, nullptr, event, 0, 0);
    if (!first) return 41;
    first->downClicked = true;
    if (panel.processEvents(nullptr, &panel, event, 0, 0) != first || first->downClicked) return 42;
    Callback callback;
    GeneralListener kept;
    {
        GeneralListener original(&callback, &Callback::increment);
        kept = original;
    }
    kept.call();
    GeneralListener copied = kept;
    kept = GeneralListener();
    copied.call();
    if (callback.count != 2) return 43;
    std::puts("PASS: borrowed event tracker stable/reset; copied listener retains ownership");
    if (argc > 1) {
        gfxpp app("ownership SDL smoke", gfxpp::_2D, false, true, 64, 64);
        if (app.getErrorFlag() != 0) return 44;
        FontManager* fonts = app.getFontManager();
        if (!fonts || !fonts->getDefaultFont() || fonts->getDefaultFont() != fonts->getFontByColor(0) || !fonts->getFontByColor(1) || fonts->getFontByColor(999)) return 45;
        if (!app.getDraw()) return 46;
        event.type = GFX_KEYDOWN;
        event.key.keysym.sym = SDLK_LCTRL;
        if (panel.processEvents(&app, &panel, event, 0, 0) != first) return 47;
        event.type = GFX_KEYUP;
        if (panel.processEvents(&app, &panel, event, 0, 0) != first) return 48;
        app.finish(); app.finish();
        std::puts("PASS: SDL borrowed font/renderer getters; key event dispatch; double cleanup");
    }
    return 0;
}
