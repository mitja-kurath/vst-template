#include "processor.h"
#include "cids.h"

#include "public.sdk/source/vst/vstaudioprocessoralgo.h"

#include <cstring>

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace QRATH {

// Defined here — one GUID per project, generated fresh (see cids.h comment)
const FUID Processor::cid(0xA1B2C3D4, 0xE5F60718, 0x9A8B7C6D, 0x5E4F3021);

Processor::Processor()
{
    setControllerClass(Controller::cid);
}

tresult PLUGIN_API Processor::initialize(FUnknown* context)
{
    tresult result = AudioEffect::initialize(context);
    if (result != kResultOk)
        return result;

    addAudioInput(STR16("Stereo In"), SpeakerArr::kStereo);
    addAudioOutput(STR16("Stereo Out"), SpeakerArr::kStereo);

    return kResultOk;
}

tresult PLUGIN_API Processor::setBusArrangements(
    SpeakerArrangement* inputs,  int32 numIns,
    SpeakerArrangement* outputs, int32 numOuts)
{
    // Accept any layout as long as in == out (true pass-through)
    if (numIns == 1 && numOuts == 1 && inputs[0] == outputs[0])
        return kResultOk;
    return kResultFalse;
}

tresult PLUGIN_API Processor::canProcessSampleSize(int32 symbolicSampleSize)
{
    return symbolicSampleSize == kSample32 ? kResultTrue : kResultFalse;
}

tresult PLUGIN_API Processor::setupProcessing(ProcessSetup& setup)
{
    return AudioEffect::setupProcessing(setup);
}

tresult PLUGIN_API Processor::process(ProcessData& data)
{
    if (data.numInputs == 0 || data.numOutputs == 0)
        return kResultOk;

    int32 numChannels = data.inputs[0].numChannels;
    uint32 sampleFramesSize = getSampleFramesSizeInBytes(processSetup, data.numSamples);
    void** in  = getChannelBuffersPointer(processSetup, data.inputs[0]);
    void** out = getChannelBuffersPointer(processSetup, data.outputs[0]);

    for (int32 ch = 0; ch < numChannels; ch++)
    {
        if (in[ch] != out[ch])
            memcpy(out[ch], in[ch], sampleFramesSize);
    }

    data.outputs[0].silenceFlags = data.inputs[0].silenceFlags;
    return kResultOk;
}

} // namespace QRATH
