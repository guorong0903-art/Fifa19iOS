// Native Android entry point for the ReXGlue 0.16.0+ title runtime.
// The SDK's REX_TITLE_APP macro supplies SDL_main and platform entry glue.

#include <rex/app/title_app.h>

#include "generated/default/fifa19_init.h"

class Fifa19AndroidApp final : public rex::app::TitleApp {
 public:
  Fifa19AndroidApp() : TitleApp("fifa19", GetRecompiledModule()) {}
};

REX_TITLE_APP(Fifa19AndroidApp)
