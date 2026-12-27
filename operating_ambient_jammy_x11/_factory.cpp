#include "acme/_start.h"
#include "acme/_.h"

__FACTORY_IMPORT void node_jammy_x11_factory(::factory::factory * pfactory);

IMPLEMENT_FACTORY(operating_ambient_jammy_x11)
{
   node_jammy_x11_factory(pfactory);
}
