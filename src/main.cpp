#include "./faust-out.cpp"

#define DEBUG 0

using namespace daisy;
using namespace daisy::seed;

static MapUI paramMap;

int main(void)
{

    // Initialize Daisy 
    hw.Init();
    hw.SetAudioBlockSize(MY_BUFFER_SIZE);
    hw.SetAudioSampleRate(DAISY_SAMPLE_RATE);

    #ifdef MIDICTRL
        daisy_midi midi_handler;
    #endif

    // For debug only
    #if DEBUG
    daisy::System::Delay(500);
    hw.StartLog();
    #endif
    
    daisy::System::Delay(500);
    
    /*
        DSP Initialization
    */
    #ifdef USE_SDRAM 
        memory_manager.init();
        mydsp::fManager = &memory_manager;
        DSP.memoryCreate();
        mydsp::classInit(MY_SAMPLE_RATE);
        DSP.instanceInit(MY_SAMPLE_RATE);
    #else 
        DSP.init(MY_SAMPLE_RATE);
    #endif

    /*
        Controllers setup
    */
    DSP.buildUserInterface(&paramMap);

    // Initialize 4 ADC channels: A0-A3 = photoresistors
    AdcChannelConfig adc_cfg[4];
    adc_cfg[0].InitSingle(seed::A0);
    adc_cfg[1].InitSingle(seed::A1);
    adc_cfg[2].InitSingle(seed::A2);
    adc_cfg[3].InitSingle(seed::A3);
    hw.adc.Init(adc_cfg, 4);
    hw.adc.Start();

    hw.StartAudio(AudioCallback);   // AudioCallback defined in architecture file

    // daisy::System::Delay(250);

    #if DEBUG
    hw.StartLog();
    #endif

    while(1) {
        #ifdef MIDICTRL
            midi_handler.processMidi();
        #endif

        // Read ADC
        float adcReads[4] = {
            hw.adc.GetFloat(0),
            hw.adc.GetFloat(1),
            hw.adc.GetFloat(2),
            hw.adc.GetFloat(3),
        };

        #if DEBUG
        // DEBUG output
        char buf[128];
        snprintf(buf, sizeof(buf), "[A0] %d.%03d [A1] %d.%03d [A2] %d.%03d [A3] %d.%03d [A4] %d.%03d",
            (int)adcReads[0], (int)(adcReads[0] * 1000) % 1000,
            (int)adcReads[1], (int)(adcReads[1] * 1000) % 1000,
            (int)adcReads[2], (int)(adcReads[2] * 1000) % 1000,
            (int)adcReads[3], (int)(adcReads[3] * 1000) % 1000,
            (int)adcReads[4], (int)(adcReads[4] * 1000) % 1000);
        hw.PrintLine(buf);
        #endif

        daisy::System::Delay(10);
    }
}