#include "controller.h"
#include "cids.h"

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace QRATH {

// Defined here — must differ from Processor::cid
const FUID Controller::cid(0xF0E1D2C3, 0xB4A59687, 0x78695A4B, 0x3C2D1E0F);

tresult PLUGIN_API Controller::initialize(FUnknown* context)
{
    tresult result = EditController::initialize(context);
    if (result != kResultOk)
        return result;

    // No parameters for the pass-through template.
    // Add parameters here in derived projects.

    return kResultOk;
}

} // namespace QRATH
