#include "resident_pressure_internal.h"

/* BCC6..BE36. Return D as well as its retained 013E publication. */
PcmStatus pcm_resident_pressure_shape(Pcm *pcm,uint16_t *out)
{
    bool fault,range,event,latch;
    uint8_t gear,index,age,v,limit;
    uint16_t ratio,bound,result=0;
    SYS_RUN(test(pcm,0x98,4,&fault));
    if(!fault) SYS_RUN(test(pcm,0xa2,0x70,&fault));
    if(fault) {
        SYS_RUN(pcm_update8(pcm,0x8e,1,0));
        goto publish;
    }
    SYS_RUN(test(pcm,0x83,1,&event));
    if(event) {
        SYS_RUN(pcm_update8(pcm,0x8e,0,1));
        SYS_RUN(pcm_update8(pcm,0x8f,1,0));
        SYS_RUN(pcm_write8(pcm,0x13d,0));
        SYS_RUN(pcm_write8(pcm,0x13c,0));
        goto publish;
    }
    SYS_RUN(test(pcm,0x83,8,&event));
    if(event) goto steady;
    SYS_RUN(test(pcm,0x8e,1,&latch));
    if(!latch) goto steady;
    SYS_RUN(pcm_read8(pcm,0xd9,&gear));
    index=(uint8_t)(gear-1u);
    if(index&128u) goto steady;
    SYS_RUN(pcm_read8(pcm,0xdb,&age));
    SYS_RUN(pcm_read8(pcm,0x5f2du+index,&limit));
    if(age>=limit) goto steady;
    if(index<2) {
        index=(uint8_t)(2u*index);
        SYS_RUN(pcm_read16(pcm,0x5f19u+index,&bound));
        SYS_RUN(pcm_read16(pcm,0xf9,&ratio));
        if(bound<=ratio) goto publish;
        SYS_RUN(test(pcm,0x91,0x10,&range));
        if(range) goto steady;
        SYS_RUN(shape_seed(pcm,index));
        SYS_RUN(pcm_read8(pcm,0xd9,&gear));
        index=(uint8_t)(2u*(uint8_t)(gear-1u));
        SYS_RUN(indexed_curve(pcm,0xbe37,index,&v));
        SYS_RUN(pcm_read8(pcm,0xf9,&age));
        if(v<age) {
            SYS_RUN(shape_rate(pcm,0xbe3d,index,&result));
            goto publish;
        }
        SYS_RUN(pcm_read16(pcm,0x5f1du+index,&bound));
        SYS_RUN(pcm_read16(pcm,0xf9,&ratio));
        if(bound>=ratio) {
            SYS_RUN(pcm_read8(pcm,0x13d,&age));
            SYS_RUN(pcm_write8(pcm,0x13d,(uint8_t)(age+1u)));
            SYS_RUN(indexed_curve(pcm,0xbe49,index,&v));
            SYS_RUN(pcm_read8(pcm,0x13d,&age));
            if(v<age) goto steady;
        }
        SYS_RUN(shape_rate(pcm,0xbe43,index,&result));
        goto publish;
    }
    SYS_RUN(curve(pcm,0x6864,0xb2,&v));
    SYS_RUN(pcm_read8(pcm,0x13c,&age));
    if(v>=age) {
        SYS_RUN(copy8(pcm,0xdb,0x13c));
        goto publish;
    }
    SYS_RUN(curve(pcm,0x6787,0xb2,&v));
    SYS_RUN(pcm_read8(pcm,0x13c,&age));
    unsigned sum=(unsigned)v+age;
    SYS_RUN(pcm_read8(pcm,0xdb,&limit));
    if((sum>255u?255u:sum)>=limit) {
        SYS_RUN(shape_seed(pcm,4));
        SYS_RUN(shape_rate(pcm,0xbe3d,4,&result));
        goto publish;
    }
    SYS_RUN(indexed_curve(pcm,0xbe49,4,&v));
    SYS_RUN(pcm_read8(pcm,0x13d,&age));
    if(v<age) goto steady;
    SYS_RUN(pcm_write8(pcm,0x13d,(uint8_t)(age+1u)));
    SYS_RUN(shape_rate(pcm,0xbe43,4,&result));
    goto publish;
steady:
    SYS_RUN(pcm_update8(pcm,0x8e,1,0));
    SYS_RUN(pcm_read8(pcm,0xd9,&gear));
    if(gear) {
        SYS_RUN(curve(pcm,(uint16_t)(0x6754u+(uint8_t)(17u*(gear-1u))),0xb2,&v));
        result=(uint16_t)((uint16_t)(uint8_t)(v-128u)<<8);
    }
publish:
    *out=result;
    return pcm_write16(pcm,0x13e,result);
}
