/* Persistent logical-device comparison fixture. No ROM execution in C,
 * no substitute task callbacks, and no reset between admitted passes. */
#define PCM_CONTROLLER_TEST_MAIN inherited_controller_main
#include "../tests/fuel_controller_test.c"
#undef PCM_CONTROLLER_TEST_MAIN
#include "../tests/serial_fixture_map.h"
#include "../tests/service_fixture_map.h"
#include "scheduler.h"
#include "calibration.h"

#define B(a,m) {a,8,0,1,offsetof(Pcm,m)}
#define W(a,m) {a,16,0,1,offsetof(Pcm,m)}
#define F(a,b,m) {a,0,b,1,offsetof(Pcm,m)}
static const Mapping joined_map[]={
 B(2,scheduler.phase),B(3,scheduler.busy_phase),F(0x4f,4,scheduler.busy),
 F(0x3a,0x20,scheduler.pending),F(0,1,scheduler.timer_seen),
 F(0x86,0x40,scheduler.profiling_enabled),F(0x43,0x20,scheduler.epoch_toggle),
 W(0xfd,scheduler.run_counter),F(4,0x10,scheduler.clear_after_run_count),
 F(0x1a,0x20,runtime.special_fast_group),F(0x3b,0x10,runtime.engine_service),
 F(0x72,0x80,runtime.service_output_mirror),F(0x43,0x80,runtime.first_conversion),
 B(0xfb,io.brake_count),F(0x9c,1,io.brake_active),
 B(0x229,spark.map_fault_count),F(0x18,0x10,spark.map_fault),W(0x260,spark.reference_age),
 B(0xd9,transmission.selected_gear),B(0x8a,transmission.tcc_flags),
 B(0x8b,transmission.tcc_state),W(0x126,transmission.tcc_command),
 W(0x12b,transmission.tcc_lower_limit),B(0x4c,transmission.output_shadow)
};
#undef B
#undef W
#undef F
static void joined_transfer(Pcm *pcm,uint8_t *mem,bool load)
{
    transfer(pcm,mem,serial_state_map,SIZE(serial_state_map),load);
    transfer(pcm,mem,service_state_map,SIZE(service_state_map),load);
    transfer(pcm,mem,joined_map,SIZE(joined_map),load);
    for(unsigned i=0;i<16;++i) {
        unsigned a=0x2d3+2*i;
        if(load) pcm->scheduler.peak_counts[i]=word(mem,a);
        else { mem[a]=(uint8_t)(pcm->scheduler.peak_counts[i]>>8);
               mem[a+1]=(uint8_t)pcm->scheduler.peak_counts[i]; }
    }
}
static bool device(uint16_t a)
{ return a==0x0f00||(a>=0x3000 && a<0x3070)||(a>=0x3fc0 && a<0x4000); }
static bool allowed(uint16_t a)
{ return a<0x400||(a>=0x800&&a<0x900)||device(a)||a>=0x4000||a==0x1800||a==0x1801; }
static PcmStatus probe_read8(void *ctx,uint16_t a,uint8_t *out)
{
    Fixture *f=ctx;
    if(!allowed(a)) { fprintf(stderr,"unmodeled read %04x\n",(unsigned)a);return PCM_NO_HARDWARE; }
    controller_transfer(f,false);
    *out=f->memory[a];
    if(a==0x3030) *out|=0x80; /* explicit immediate-ready fixture */
    return PCM_OK;
}
static PcmStatus probe_read16(void *ctx,uint16_t a,uint16_t *out)
{
    uint8_t h,l;PcmStatus status=probe_read8(ctx,a,&h);
    if(status!=PCM_OK)return status;
    status=probe_read8(ctx,(uint16_t)(a+1u),&l);
    if(status==PCM_OK)*out=(uint16_t)((uint16_t)h<<8)|l;
    return status;
}
static PcmStatus probe_write8(void *ctx,uint16_t a,uint8_t value)
{
    Fixture *f=ctx;
    if(!allowed(a)||a>=0x4000||a==0x1800||a==0x1801) {
        fprintf(stderr,"unmodeled write %04x\n",(unsigned)a);return PCM_NO_HARDWARE;
    }
    controller_transfer(f,false);
    if(device(a)) { PcmStatus s=record(f,'W',8,a,value);if(s!=PCM_OK)return s; }
    f->memory[a]=value;controller_transfer(f,true);return PCM_OK;
}
static PcmStatus probe_write16(void *ctx,uint16_t a,uint16_t value)
{
    Fixture *f=ctx;uint16_t next=(uint16_t)(a+1u);
    if(!allowed(a)||!allowed(next)||a>=0x3fff||a==0x1800||a==0x1801) {
        fprintf(stderr,"unmodeled word write %04x\n",(unsigned)a);return PCM_NO_HARDWARE;
    }
    controller_transfer(f,false);
    if(device(a)) { PcmStatus s=record(f,'W',16,a,value);if(s!=PCM_OK)return s; }
    f->memory[a]=(uint8_t)(value>>8);f->memory[next]=(uint8_t)value;
    controller_transfer(f,true);return PCM_OK;
}
static PcmStatus probe_mask(void *ctx,bool masked)
{
    Fixture *f=ctx;f->masked=masked;
    return PCM_OK; /* no asynchronous arrivals in this first domain */
}
static PcmStatus probe_delay(void *ctx,uint16_t cycles)
{
    (void)ctx;(void)cycles;
    return PCM_OK; /* frozen logical timer, not a cycle-accurate device */
}
static void snapshot(Fixture *f,PcmStatus status)
{
    controller_transfer(f,false);
    printf("{\"status\":%u,\"unresolved\":%u,\"masked\":%u,\"state\":\"",
       (unsigned)status,(unsigned)f->pcm->unresolved_task,(unsigned)f->masked);
    for(unsigned a=0;a<0x3b0;++a) printf("%02x",(unsigned)f->memory[a]);
    for(unsigned a=0x800;a<0x900;++a) printf("%02x",(unsigned)f->memory[a]);
    printf("\",\"events\":[");
    for(unsigned i=0;i<f->used;++i) {
        Event *e=&f->events[i];
        printf("%s[%u,%u,%u]",i?",":"",e->address,e->width,e->value);
    }
    puts("]}");fflush(stdout);
}
int main(int argc,char **argv)
{
    if(argc!=2)return 2;
    FILE *image=fopen(argv[1],"rb");
    if(!image)return 2;
    if(fread(stock,1,sizeof(stock),image)!=sizeof(stock)){fclose(image);return 2;}
    fclose(image);
    static Fixture f;static Pcm pcm;static Profiles profiles;
    controller_init(&f,&pcm,&profiles);
    memcpy(f.memory,stock,sizeof(stock));
    controller_profile(&f,&profiles);
    profiles.root.spark=&pcm_reference_spark_calibration;
    profiles.root.transmission=&pcm_reference_transmission_calibration;
    profiles.root.ac=&pcm_reference_ac_calibration;
    profiles.root.environment=&pcm_reference_environment_calibration;
    f.extra_transfer=joined_transfer;
    /* Do not inherit any isolated fixture task substitutions. */
    memset(f.platform.task,0,sizeof(f.platform.task));
    f.platform.read8=probe_read8;f.platform.read16=probe_read16;
    f.platform.write8=probe_write8;f.platform.write16=probe_write16;
    f.platform.mask_irq=probe_mask;f.platform.delay_cycles=probe_delay;
    f.platform.enable_resident_fuel_cycle=true;
    f.platform.bind_fuel_ram_owners=true;
    f.platform.enable_resident_slow_slots=true;
    f.platform.enable_resident_transmission_input=true;
    f.platform.enable_resident_pressure_tcc=true;
    controller_transfer(&f,true);
    snapshot(&f,PCM_OK);
    unsigned count;
    while(scanf("%u",&count)==1) {
        if(count>16)return 2;
        controller_transfer(&f,false);
        for(unsigned i=0;i<count;++i) {
            unsigned a,v;
            if(scanf("%u%u",&a,&v)!=2||a>0xffffu||v>255u||!device((uint16_t)a))return 2;
            f.memory[a]=(uint8_t)v;
        }
        controller_transfer(&f,true);
        f.used=f.attempts=0;f.masked=false;pcm.unresolved_task=PCM_TASK_COUNT;
        PcmStatus status=pcm_dispatcher(&pcm);
        snapshot(&f,status);
        if(status!=PCM_OK)break;
    }
    return 0;
}
