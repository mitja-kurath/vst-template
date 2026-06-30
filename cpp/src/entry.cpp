#include "processor.h"
#include "controller.h"
#include "cids.h"
#include "version.h"

#include "public.sdk/source/main/pluginfactory.h"

BEGIN_FACTORY_DEF("QRATH Audio",
                  "https://qrath.ch",
                  "info@qrath.ch")

    DEF_CLASS2(INLINE_UID_FROM_FUID(QRATH::Processor::cid),
               PClassInfo::kManyInstances,
               kVstAudioEffectClass,
               "TemplatePlugin",
               Vst::kDistributable,
               "Fx",
               FULL_VERSION_STR,
               kVstVersionString,
               QRATH::Processor::createInstance)

    DEF_CLASS2(INLINE_UID_FROM_FUID(QRATH::Controller::cid),
               PClassInfo::kManyInstances,
               kVstComponentControllerClass,
               "TemplatePlugin" "Controller",
               0,
               "",
               FULL_VERSION_STR,
               kVstVersionString,
               QRATH::Controller::createInstance)

END_FACTORY