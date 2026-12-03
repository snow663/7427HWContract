#include "resident_pressure_internal.h"

/* B587..B88C, stage order and headroom state preserved. */
PcmStatus pcm_resident_pressure_main(Pcm *pcm)
{
    uint8_t a,b,v,gear,index,throttle,temp,col,cap;
    uint16_t table,shape;
    bool set;
    SYS_RUN(pcm_read8(pcm,0x111,&a));
    if(a) return pcm_write8(pcm,0xe2,a);
    SYS_RUN(pcm_read8(pcm,0x9f,&b));
    SYS_RUN(test(pcm,0xa2,0x20,&set));
    v=0;
    if(!set) SYS_RUN(pcm_read8(pcm,0xd7,&v));
    SYS_RUN(pcm_read16(pcm,(uint16_t)((v&128u?0xb967u:0xb961u)+(b&6u)),&table));
    SYS_RUN(pcm_read8(pcm,0xb2,&throttle));
    SYS_RUN(egr_surface(pcm,throttle,(uint8_t)(2u*v),table,&a));
    SYS_RUN(down_snapshot(pcm,&gear));
    index=(uint8_t)(gear-1u);
    if(!(index&128u)) {
        SYS_RUN(pcm_read8(pcm,0x115u+index,&v));
        if(!v) {
            SYS_RUN(pattern_index(pcm,&index));
            SYS_RUN(pcm_read16(pcm,0xb96du+index,&table));
            if(table) {
                SYS_RUN(curve(pcm,table,0xb2,&v));
                v=(uint8_t)(v-128u);
            }
        }
        a=add8(a,v);
    }
    SYS_RUN(pcm_pressure_adaptive_cell(pcm,&v));
    int reduced=s8(v);
    reduced=reduced>=0?reduced/8:-((-reduced+7)/8);
    a=add8(a,(uint8_t)reduced);
    SYS_RUN(pcm_read8(pcm,0xd9,&gear));
    SYS_RUN(pcm_read16(pcm,0xb991u+(uint8_t)(gear<<1),&table));
    if(table) {
        SYS_RUN(pcm_read8(pcm,0xb5,&temp));
        SYS_RUN(temperature_column(pcm,&col));
        SYS_RUN(egr_surface(pcm,col,(uint8_t)(((uint16_t)temp*160u)>>8),table,&v));
        a=add8(a,(uint8_t)(v-128u));
    }
    SYS_RUN(pcm_resident_pressure_shape(pcm,&shape));
    a=add8(a,(uint8_t)(shape>>8));
    SYS_RUN(pcm_pressure_shift_reduction(pcm,a,&a));
    SYS_RUN(test(pcm,0x83,0x10,&set));
    if(set) {
        SYS_RUN(pcm_read8(pcm,0xd9,&index));
        SYS_RUN(pattern_index(pcm,&index));
        SYS_RUN(pcm_read16(pcm,0xb97fu+index,&table));
        if(table) {
            SYS_RUN(pcm_read8(pcm,0xd7,&v));
            SYS_RUN(pcm_read8(pcm,table,&b));
            v=v<b?0:(uint8_t)(v-b);
            SYS_RUN(pcm_read8(pcm,table+1u,&b));
            if(v>b) v=b;
            SYS_RUN(egr_scaled(pcm,v,table+2u,&v));
            a=add8(a,(uint8_t)(v-128u));
        }
    }
    SYS_RUN(pcm_pressure_modifiers(pcm,a,&a));
    SYS_RUN(down_snapshot(pcm,&gear));
    index=(uint8_t)(gear-1u);
    v=0;
    if(!(index&128u)) {
        SYS_RUN(pcm_read16(pcm,0xb999u+(uint8_t)(index<<1),&table));
        if(table) SYS_RUN(curve(pcm,table,0xb2,&v));
    }
    SYS_RUN(pressure_baro(pcm,v,&a));
    SYS_RUN(pcm_write8(pcm,0x142,a));
    SYS_RUN(speed_floor(pcm,&a));
    SYS_RUN(engagement(pcm,&a));
    SYS_RUN(test(pcm,0x9c,2,&set));
    if(set) {
        SYS_RUN(pcm_read8(pcm,0xd9,&gear));
        SYS_RUN(pcm_read8(pcm,0x5f21u+gear,&v));
        a=sub8(a,v);
        if(a&128u) a=0;
    }
    SYS_RUN(pcm_read8(pcm,0x5f2c,&cap));
    /* B855 SBA; RORA/ROLA reconstruct A and set V=N xor carry. */
    { uint8_t diff=(uint8_t)(cap-a); bool borrow=cap<a;
      bool overflow=((diff&128u)!=0)!=borrow;
      v=overflow?(uint8_t)(127u+borrow):diff; }
    SYS_RUN(pcm_read8(pcm,0xe0,&b));
    if(s8(v)<s8(b)) SYS_RUN(pcm_write8(pcm,0xe0,v));
    SYS_RUN(pcm_read8(pcm,0xdf,&b));
    if(s8(a)<s8(b)) SYS_RUN(pcm_write8(pcm,0xdf,a));
    SYS_RUN(test(pcm,0x98,8,&set));
    if(!set) {
        SYS_RUN(pcm_transmission_fault_gate_664(pcm));
        SYS_RUN(test(pcm,0x98,0x20,&set));
    }
    if(set||cap<a) a=cap;
    SYS_RUN(pcm_read8(pcm,0x112,&v));
    a=add8(a,v);
    if(a&128u) a=0;
    return pcm_write8(pcm,0xe2,a);
}
