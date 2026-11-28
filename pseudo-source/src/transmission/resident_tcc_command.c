#include "resident_pressure_internal.h"

PcmStatus pcm_resident_tcc_command(Pcm *pcm)
{
    bool set;
    SYS_RUN(test(pcm,0x8a,0x10,&set));
    if(set) return PCM_OK;
    SYS_RUN(test(pcm,0x8b,4,&set));
    if(set) return apply(pcm);
    SYS_RUN(test(pcm,0x8b,2,&set));
    return set?release(pcm):clear_tcc(pcm,false);
}
