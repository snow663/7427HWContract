#include "resident_pressure_internal.h"

/* B56B dispatches only when both calibration bits are clear. */
PcmStatus pcm_resident_pressure_group(Pcm *pcm)
{
    bool set;
    SYS_RUN(test(pcm,0x400f,0xc0,&set));
    if(set) return PCM_OK;
    SYS_RUN(pcm_resident_pressure_main(pcm));
    SYS_RUN(pcm_pressure_current_reference(pcm));
    SYS_RUN(pcm_pressure_learning_count(pcm));
    SYS_RUN(pcm_tcc_event_timers(pcm));
    SYS_RUN(pcm_tcc_throttle_events(pcm));
    return pcm_resident_tcc_command(pcm);
}
