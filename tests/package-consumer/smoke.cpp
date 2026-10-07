#include <Frontend/GFXUtilities/vec3.h>
#include <Frontend/Graphics/InputState.h>
#include <Frontend/Graphics/graphics.h>
#include <Backend/Plotter/Plotter.h>
#ifdef GFX_HAVE_OPENGL
#include <Frontend/GUI/Text/GLTextRenderer.h>
#endif
#include <cstdio>
#include <cmath>
#include <cstring>
int main(int argc, char** argv) {
#ifdef GFX_HAVE_OPENGL
    GLTextRenderer text;
    if (text.measureTextWidth("") != 0) return 10;
#endif
    Vec3 v(3,4,0);
    if(std::fabs(v.length()-5.0)>1e-10) return 11;
    InputState input;
    input.handleKeyEvent(GFX_KEYDOWN, SDLK_LCTRL);
    if(!input.CTRLPressed) return 12;
    input.handleKeyEvent(GFX_KEYUP, SDLK_LCTRL);
    if(input.CTRLPressed) return 13;
    std::printf("PASS: Vec3 and InputState\n");
    if(argc > 1) {
        gfxpp app("Linux branch smoke", gfxpp::_2D, false, true, 64, 64);
        std::printf("gfxpp init result=%d backend=%d dimensions=%dx%d sizeof=%lu\n", app.getErrorFlag(), (int)app.getRenderBackend(), app.getWidth(), app.getHeight(), (unsigned long)sizeof(app));
        if(app.getErrorFlag() == 0 && app.getDraw()) {
            app.getDraw()->setDrawColor(1,2,3,255);
            app.getDraw()->clear();
            GfxRect rect = {1,1,20,20};
            app.getDraw()->fillRect(&rect);
            app.getDraw()->present();
        }
        int result=app.getErrorFlag();
        app.finish(); app.finish();
        if(std::strcmp(argv[1], "expect-display")==0 && result != 0) return 14;
    }
    return 0;
}
