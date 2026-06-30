#pragma once

#include "public.sdk/source/vst/vsteditcontroller.h"

namespace QRATH {

class Controller : public Steinberg::Vst::EditController
{
public:
    static Steinberg::FUnknown* createInstance(void*)
    { return (Steinberg::Vst::IEditController*)new Controller(); }

    static const Steinberg::FUID cid;

    Steinberg::tresult PLUGIN_API initialize(Steinberg::FUnknown* context) SMTG_OVERRIDE;
};

} // namespace QRATH
