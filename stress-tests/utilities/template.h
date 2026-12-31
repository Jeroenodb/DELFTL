#pragma once
// The real contest template, minus its main(), so that tests see exactly the
// macros and typedefs that are printed in the reference document.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type" // only a real main may omit return
#define main template_main
#include "../../content/contest/template.h"
#undef main
#pragma GCC diagnostic pop
