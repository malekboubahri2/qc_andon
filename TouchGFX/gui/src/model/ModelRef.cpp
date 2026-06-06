#include <gui/model/ModelRef.hpp>

namespace ModelRef
{
static Model* g_model = 0;

void set(Model* m)
{
    g_model = m;
}

Model* get()
{
    return g_model;
}
}
