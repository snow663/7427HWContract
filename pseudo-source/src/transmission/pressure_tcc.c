#include "control.h"
#include "resident_transmission.h"
/* B56B resident group available for a coherent logical provider. Existing
 * default supplied-task contract stays intact until controller integration. */
PcmStatus pcm_pressure_tcc(Pcm *pcm)
{
    if(pcm==NULL||pcm->platform==NULL)return PCM_BAD_CONFIGURATION;
    if(pcm->platform->enable_resident_pressure_tcc)
        return pcm_resident_pressure_group(pcm);
    return pcm_run_task(pcm,PCM_PRESSURE_TCC);
}
