#!/usr/bin/env python3
"""Generate the rev 0.1 bench interface drawings from explicit pin/net contracts.
Run in this directory or from elsewhere; output is deterministic. No PCM pin is asserted.
"""
import csv, json, pathlib, uuid
P=pathlib.Path(__file__).resolve().parent
RP='RP_3V3'; V='TGT_VIO'; G='GND'
# A/B transceiver exact PW 24-pin pinout, TI SCES584. Fixed B->A uses application-specific input/output pin types.
def tx245(a,b,direction,oe):
    assert len(a)==len(b)==8
    return [(1,'VCCA','power_in',RP),(2,'DIR','input',direction)]+[(3+i,'A'+str(i+1),('output' if direction==G else 'bidirectional'),n) for i,n in enumerate(a)]+[(11,'GND','power_in',G),(12,'GND','power_in',G),(13,'GND','power_in',G)]+[(21-i,'B'+str(i+1),('input' if direction==G else 'bidirectional'),n) for i,n in enumerate(b)]+[(22,'OE#','input',oe),(23,'VCCB','power_in',V),(24,'VCCB','power_in',V)]
def quad(gates):
    # SOIC/TSSOP pins of SN74LVC08A and SN74LVC00A, not BGA.
    nums=[(1,2,3),(4,5,6),(9,10,8),(12,13,11)]
    out=[]
    for i,((a,b,y),(na,nb,ny)) in enumerate(zip(gates,nums),1):
        out += [(na,f'{i}A','input',a),(nb,f'{i}B','input',b),(ny,f'{i}Y','output',y)]
    return out+[(7,'GND','power_in',G),(14,'VCC','power_in',RP)]
def nand_od(a,b,y):
    return [(1,'A','input',a),(2,'B','input',b),(3,'GND','power_in',G),(4,'Y OD','open_collector',y),(5,'VCC','power_in',RP)]
def conn(pins):
    return [(i+1,name,'power_out' if name in ('3V3_OUT','GND_RETURN','VIO_SOURCE') else 'passive',net) for i,(name,net) in enumerate(pins)]
# Pin/net declarations below are the electrical intent; placement data is separate.
def mk(ref,val,kind,pins,loc,**kw):return dict(ref=ref,value=val,kind=kind,pins=pins,loc=loc,**kw)
def R(ref,val,a,b,loc,dnp=False):return mk(ref,val,'res',[(1,'','passive',a),(2,'','passive',b)],loc,dnp=dnp,package='0603 or through-hole; 1%, >=0.125 W')
def C(ref,val,a,b,loc):return mk(ref,val,'cap',[(1,'','passive',a),(2,'','passive',b)],loc,package='X7R >=16 V')
def J(ref,val,pins,loc,side='right'):return mk(ref,val,'conn',conn(pins),loc,side=side,package='numbered bench patch header; verify mating view')
def JP(ref,val,a,b,loc):return mk(ref,val,'jumper',[(1,'','passive',a),(2,'','passive',b)],loc,package='2-pin removable shunt, normally OPEN')
def U(ref,val,pins,loc,pack):
    return mk(ref,val,'ic',pins,loc,package=pack)
# Use short signal names on schematics; connector names contain GPIO and signal identifiers.
B=[]
B.append(J('J1','RP2350 BDM patch',[('GND_RETURN',G),('3V3_OUT',RP),('GP4','BKPT_LO'),('GP5','DSI_LO'),('GP6','DSO_3V3'),('GP7','FRZ_3V3'),('GP8','RESET_LO'),('GP9','RESET_3V3'),('GP28','PRESENT')],(46,63)))
B.append(U('U1','SN74LVC8T245PWR',tx245(['DSO_3V3','FRZ_3V3','RESET_3V3','PRESENT',None,None,None,None],['T_DSO','T_FREEZE','T_RESET_N',V,G,G,G,G],G,G),(180.34,63.5),'TSSOP-24 (PW)'))
B.append(J('J2','CPU32 BDM (AN1230)',[('DS / unused',None),('BERR / unused',None),('VSS',G),('BKPT/DSCLK','T_BKPT_N'),('VSS',G),('FREEZE','T_FREEZE'),('RESET#','T_RESET_N'),('IFETCH/DSI','T_DSI'),('VIO_SOURCE',V),('IPIPE/DSO','T_DSO')],(335.28,63.5),'left'))
B.append(U('U2','SN74LVC2G06DBVR',[(1,'1A','input','BKPT_LO'),(2,'GND','power_in',G),(3,'2A','input','RESET_LO'),(4,'2Y OD','open_collector','RESET_SINK'),(5,'VCC','power_in',RP),(6,'1Y OD','open_collector','BKPT_SINK')],(100.33,125.73),'SOT-23-6 DBV'))
B.append(U('U3','SN74LVC1G38DBVR',nand_od('DSI_LO','FRZ_3V3','DSI_SINK'),(247.65,125.73),'SOT-23-5 DBV'))
# Isolate each sink by a normally-open jumper. Resistors are between gate and target.
for i,(name,l,r) in enumerate([('BKPT','BKPT_SINK','T_BKPT_N'),('RESET','RESET_SINK','T_RESET_N'),('DSI','DSI_SINK','T_DSI')],1):
    B.append(R(f'R{i}', '47R',l,name+'_LINK',(65+120*(i-1),157.48)))
    B.append(JP(f'JP{i}', 'OPEN',name+'_LINK',r,(125+120*(i-1),157.48)))
# Optional pull-ups to verified target VIO, no separate adapter-driven high voltage.
bp=[('10k','BKPT_LO',G,False),('10k','DSI_LO',G,False),('10k','RESET_LO',G,False),
    ('100k','DSO_3V3',G,False),('100k','FRZ_3V3',G,False),('100k','RESET_3V3',G,False),('100k','PRESENT',G,False),
    ('2.2k DNP',V,'T_BKPT_N',True),('2.2k DNP',V,'T_DSI',True)]
for i,(val,a,b,dnp) in enumerate(bp,4):
    j=i-4;B.append(R(f'R{i}',val,a,b,(52+74*(j%5),190+15*(j//5)),dnp))
for i,(v,a,b) in enumerate([('100n',RP,G),('100n',V,G),('100n',V,G),('100n',RP,G),('100n',RP,G),('1u',RP,G),('1u',V,G)],1):
    j=i-1;B.append(C(f'C{i}',v,a,b,(52+74*(j%5),226+15*(j//5))))
# DLC: CPU DATA8-15 to RP GP10-17, control port read-only, hard mode plug,
# physical CS and IRQ separation. Separate VIO domains are never tied to RP3V3.
D=[]
dataA=[f'P_D{i}' for i in range(8)];dataB=[f'T_D{i+8}' for i in range(8)]
D.append(J('J1','RP2350 DLC patch',[('GND_RETURN',G),('3V3_OUT',RP)]+[(f'GP{10+i}',n) for i,n in enumerate(dataA)]+[('GP18','NCS_3V3'),('GP19','A0_3V3'),('GP20','RW_3V3'),('GP21','E_3V3'),('GP0','IRQ_3V3'),('GP22','IRQ_LO'),('GP26','FW_ARM'),('GP27','READY')],(39.37,64.77)))
# U1 B-side stub series resistors are placed below; prevent long stub ringing, not contention protection.
D.append(U('U1','SN74LVC8T245PWR',tx245(dataA,[f'B_D{i}' for i in range(8)],'DIR','DATA_OE_N'),(137.16,66.04),'TSSOP-24 PW'))
D.append(U('U2','SN74LVC8T245PWR',tx245(['NCS_3V3','A0_3V3','RW_3V3','E_3V3','IRQ_3V3','RESET_OK',None,None],['T_CS6_N','T_A0','T_RW','T_ECLK','T_IRQ_N','T_RESET_N',G,G],G,G),(242.57,66.04),'TSSOP-24 PW'))
D.append(J('J2','PCM CPU-side patch',[('GND',G),('VIO_SOURCE',V)]+[(f'DATA{i+8}',n) for i,n in enumerate(dataB)]+[('CS6#','T_CS6_N'),('A0','T_A0'),('R/W','T_RW'),('ECLK','T_ECLK'),('IRQ1#?','T_IRQ_N'),('RESET#','T_RESET_N')],(354.33,64.77),'left'))
D.append(J('J3','OEM DLC cut-side',[('CS6# IN','OEM_CS_N'),('IRQ# OUT','OEM_IRQ_N'),('GND',G)],(33.02,129.54)))
D.append(J('J4','Keyed mode plug',[('CPU_CS#','T_CS6_N'),('OEM_CS#','OEM_CS_N'),('CPU_IRQ#','T_IRQ_N'),('OEM_IRQ#','OEM_IRQ_N'),('EMU_IRQ#','EMU_IRQ_N'),('ARM','STRAP'),('3V3',RP),('GND',G)],(33.02,157.48)))
D.append(U('U3','SN74LVC08APWR',quad([('STRAP','FW_ARM','ARM'),('ARM','RW_3V3','DIR'),('CS_ACTIVE','E_3V3','SEL0'),('SEL0','RESET_OK','SELECT')]),(137.16,137.16),'TSSOP-14 PW'))
D.append(U('U4','SN74LVC00APWR',quad([('NCS_3V3','NCS_3V3','CS_ACTIVE'),('READY','READY','NOT_READY'),('DIR','NOT_READY','ALLOW'),('SELECT','ALLOW','DATA_OE_N')]),(242.57,137.16),'TSSOP-14 PW'))
D.append(U('U5','SN74LVC1G38DBVR',nand_od('ARM','IRQ_LO','EMU_IRQ_N'),(354.33,137.16),'SOT-23-5 DBV'))
# Data resistors, RP-side bias (never add data pulldowns on target: reset mode straps).
dp=[('33R',f'B_D{i}',dataB[i],False) for i in range(8)]+[('100k',d,G,False) for d in dataA]+[
('100k','NCS_3V3',RP,False),('100k','A0_3V3',G,False),('100k','RW_3V3',G,False),('100k','E_3V3',G,False),
('100k','IRQ_3V3',RP,False),('100k','RESET_OK',G,False),
('10k','FW_ARM',G,False),('10k','READY',G,False),('10k','IRQ_LO',G,False),('10k','STRAP',G,False),
('10k','DATA_OE_N',RP,False),('100k','DIR',G,False),
('10k',V,'OEM_CS_N',False),('10k DNP',V,'T_IRQ_N',True)]
for i,(val,a,b,dnp) in enumerate(dp,1):
    j=i-1;D.append(R(f'R{i}',val,a,b,(49+75*(j%5),188+10.16*(j//5)),dnp))
for i,(val,a,b) in enumerate([('100n',RP,G),('100n',V,G),('100n',V,G),('100n',RP,G),('100n',V,G),('100n',V,G),('100n',RP,G),('100n',RP,G),('100n',RP,G),('1u',RP,G),('1u',V,G)],1):
    # 11 capacitors across three rows below resistor array
    j=i-1;D.append(C(f'C{i}',val,a,b,(49+75*(j%5),188+10.16*(6+j//5))))

DESIGNS={
'BDM_Bench':(B,[
(18,15,'CPU32 BDM — USB-powered bench debug interface',2.5),
(18,22,'REV 0.1 • standard BDM patch header only; GM 90-pin header positions UNKNOWN',1.4),
(18,30,'U1: B→A only. VIO is PCM regulated logic, NOT battery; VCC isolation when either rail is off.',1.27),
(18,94,'Host outputs are active-high sink requests. GP28 is VIO-present only; measure actual voltage.',1.27),
(18,103,'OPEN JP1/2/3 for passive capture. Close individually with power off after matching actual target pins.',1.27),
(18,174,'Default bias / optional target pull-ups (R11/R12 DNP until actual pull-up and rise timing verified)',1.27),
(18,217,'Decoupling: C1 U1 A, C2/C3 U1 B, C4 U2, C5 U3, C6/C7 local bulk; place at supply pins.',1.27),
(18,256,'BDM enters with BKPT low at reset release. DSI sink gated by FREEZE; target RESET uses its existing pull-up.',1.27)
]),
'DLC_Parallel_Bench':(D,[
(18,16,'J1850 DLC — CPU-side parallel capture / emulator interface',2.5),
(18,23,'REV 0.1 • no PCM pin wiring verified; STOCK plug first; no connection to 12 V or the VPW wire on this sheet',1.35),
(18,31,'A: RP2350 3.3 V; B: PCM VIO. D8–D15 only. U2 receive-only, U1 direction and enable hardware-gated.',1.27),
(18,104,'Powered-off strap only: STOCK plug links J4 1–2, 3–4, 6–8. EMULATE plug links 3–5, 6–7; OEM_CS# pulled high.',1.27),
(18,111,'Do not use EMULATE until OEM CS/IRQ physically separated and original DLC data outputs confirmed high-Z.',1.27),
(104,167,'ARM = STRAP × FW_ARM; DIR = ARM × RW; SELECT = !CS × E × RESET_OK; OE# = !(SELECT × (!DIR + READY))',1.18),
(18,177,'Series damping / local defaults (NO pull-downs on target D8–15: CPU reset straps). R30 DNP unless IRQ pull-up missing.',1.27),
(18,246,'Decoupling C1 U1A, C2/C3 U1B, C4 U2A, C5/C6 U2B, C7–9 U3–5, C10/11 local bulk.',1.15),
])
}
# Shift capacitor rows to avoid the A3 title block.
# All coordinates in mm. Generate symbolic stubs, not implicit proximity links.
def q(s):return json.dumps(str(s),ensure_ascii=False)
def uid(seed):return str(uuid.uuid5(uuid.NAMESPACE_URL,'blackbox-usb-service-v01:'+seed))
def fxy(x,y):return f'{x:.4f} {y:.4f}'
def eff(sz=1.0,justify=None,hide=False):
    return f'(effects (font (size {sz} {sz}))'+(f' (justify {justify})' if justify else '')+(' (hide yes)' if hide else '')+')'
def prop(k,v,x,y,angle=0,sz=1.0,hide=False):return f'(property {q(k)} {q(v)} (at {fxy(x,y)} {angle}) {eff(sz,hide=hide)})'
def box(x1,y1,x2,y2):return f'(rectangle (start {fxy(x1,y1)}) (end {fxy(x2,y2)}) (stroke (width 0.254) (type default)) (fill (type background)))'
def line(x1,y1,x2,y2):return f'(polyline (pts (xy {fxy(x1,y1)}) (xy {fxy(x2,y2)})) (stroke (width 0.254) (type default)) (fill (type none)))'
def circle(x,y,r):return f'(circle (center {fxy(x,y)}) (radius {r}) (stroke (width 0.254) (type default)) (fill (type none)))'
def render(design,components,notes):
    root=uid(design);libs=[];instances=[];wires=[];labels=[];ncs=[];intent=[]
    # Fix locations to electrical 1.27 mm grid.
    for c in components:
        ref=c['ref'];value=c['value'];kind=c['kind'];pins=c['pins'];cx,cy=(round(v/1.27)*1.27 for v in c['loc']);lib=design+'_'+ref
        if kind in ('res','cap','jumper'):
            anchors={1:(-5.08,0,0,2.54),2:(5.08,0,180,2.54)}
            if kind=='res':art=box(-2.54,1.016,2.54,-1.016)
            elif kind=='cap':art=line(-0.762,-2.0,-0.762,2.0)+line(0.762,-2,0.762,2)+line(-2.54,0,-0.762,0)+line(0.762,0,2.54,0)
            else:art=circle(-1.27,0,0.55)+circle(1.27,0,0.55)+line(-2.54,0,-1.82,0)+line(1.82,0,2.54,0)
            halfh=2.54;nameoff=0;showpins='(pin_numbers (hide yes)) (pin_names (hide yes))';title_y=cy-3.5;val_y=cy+3.5
        else:
            if kind=='conn':
                side=c['side'];sides=[(side,pins)];halfw=12.7
            else:
                # organize actual pin roles, A-port on left/B-port right, gate inputs left and outputs right.
                if '8T245' in value:
                    l=[p for p in pins if p[1].startswith('A') or p[1] in ('DIR','OE#','VCCA')];r=[p for p in pins if p not in l];halfw=19.05
                else:
                    l=[p for p in pins if p[2]=='input' or p[1] in ('VCC','VCCA')];r=[p for p in pins if p not in l];halfw=17.78
                sides=[('left',l),('right',r)]
            halfh=(max(len(x[1]) for x in sides)+1)*1.27
            anchors={}
            for side,ps in sides:
                for j,p in enumerate(ps):
                    xp=-halfw-5.08 if side=='left' else halfw+5.08
                    yp=(len(ps)-1)*1.27-j*2.54
                    anchors[p[0]]=(xp,yp,0 if side=='left' else 180,5.08)
            art=box(-halfw,halfh,halfw,-halfh);showpins='(pin_names (offset 0.762))';title_y=cy-halfh-2.0;val_y=cy-halfh-4.6
        libp=[];pinst=[];pins_i=[]
        for num,name,typ,net in pins:
            x,y,angle,length=anchors[num];px,py=cx+x,cy-y
            libp.append(f'(pin {typ} line (at {fxy(x,y)} {angle}) (length {length}) (name {q(name or "~")} {eff(.9)}) (number {q(num)} {eff(.85)}))')
            pinst.append(f'(pin {q(num)} (uuid "{uid(design+ref+str(num))}"))')
            pins_i.append({'number':str(num),'function':name,'net':None if net is None else '/'+net})
            if net is None:
                ncs.append(f'(no_connect (at {fxy(px,py)}) (uuid "{uid(design+ref+str(num)+"nc")}"))');continue
            l=12.7 if kind in ('res','cap','jumper') else 15.24
            xb=px-l if angle==0 else px+l
            wires.append(f'(wire (pts (xy {fxy(px,py)}) (xy {fxy(xb,py)})) (stroke (width 0) (type default)) (uuid "{uid(design+ref+str(num)+"w")}"))')
            labels.append(f'(label {q(net)} (at {fxy(xb,py)} {angle}) {eff(.87,"left bottom" if angle==0 else "right bottom")} (uuid "{uid(design+ref+str(num)+"l")}"))')
        props=prop('Reference',ref[0],0,0)+prop('Value',value,0,0)+prop('Footprint','',0,0,hide=True)+prop('Datasheet','',0,0,hide=True)
        libs.append(f'(symbol "BlackBox:{lib}" {showpins} (in_bom yes) (on_board yes) {props} (symbol "{lib}_0_1" {art}) (symbol "{lib}_1_1" {" ".join(libp)}))')
        ci=uid(design+ref)
        instances.append(f'(symbol (lib_id "BlackBox:{lib}") (at {fxy(cx,cy)} 0) (unit 1) (in_bom yes) (on_board yes) (dnp {"yes" if c.get("dnp") else "no"}) (uuid "{ci}") {prop("Reference",ref,cx,title_y)} {prop("Value",value,cx,val_y,sz=.95)} {" ".join(pinst)} (instances (project "{design}" (path "/{root}" (reference "{ref}") (unit 1)))))')
        intent.append(dict(ref=ref,value=value,package=c.get('package'),dnp=c.get('dnp',False),pins=pins_i))
    # Use user-friendly text notes; no net represented by a note.
    texts=[f'(text {q(t)} (at {fxy(x,y)} 0) {eff(sz,"left")} (uuid "{uid(design+"note"+str(i))}"))' for i,(x,y,t,sz) in enumerate(notes)]
    sch=f'(kicad_sch (version 20250114) (generator "eeschema") (uuid "{root}") (paper "A3") (title_block (title {q(design.replace("_"," "))}) (rev "0.1 bench draft")) (lib_symbols {" ".join(libs)}) {" ".join(texts+wires+labels+ncs+instances)} (sheet_instances (path "/" (page "1"))))'
    (P/(design+'.kicad_sch')).write_text(sch+'\n')
    (P/(design+'.intent.json')).write_text(json.dumps({'components':intent},indent=2)+'\n')
    # Empty native project is enough for local symbol library table discovery.
    (P/(design+'.kicad_pro')).write_text('{}\n')
    return libs,intent
if __name__=='__main__':
    l=[]; b=[]
    for name,(comp,notes) in DESIGNS.items():
        # keep every part within A3: DLC lower capacitor array y249..270; shift to y244/254/264 and note to 242?
        if name=='DLC_Parallel_Bench':
            # compact 6 resistor rows at 185..225. Caps 237..257. Avoid bottom title block by moving last row left.
            for c in comp:
                if c['ref'].startswith('R'):
                    j=int(c['ref'][1:])-1;c['loc']=(49+75*(j%5),186+9.5*(j//5))
                elif c['ref'].startswith('C'):
                    j=int(c['ref'][1:])-1;c['loc']=(49+75*(j%5),249+10*(j//5)) if j<9 else (49+75*(j-9),269)
            # Bottom-right title block occupies x300+, y253+; C10/C11 go in bottom-left.
            notes=[(x,y,t.replace('R30 DNP','R30 DNP'),s) for x,y,t,s in notes]
            notes=[(x,241 if y==246 else y,t,s) for x,y,t,s in notes]
        libs,intent=render(name,comp,notes);l.extend(libs)
        for c in intent:b.append([name,c['ref'],c['value'],c['package'], 'DNP' if c['dnp'] else ('OPEN' if c['ref'].startswith('JP') else 'fit')])
    (P/'BlackBox.kicad_sym').write_text('(kicad_symbol_lib (version 20241209) (generator "kicad_symbol_editor") '+' '.join(s.replace('symbol "BlackBox:','symbol "',1) for s in l)+')\n')
    (P/'sym-lib-table').write_text('(sym_lib_table (version 7) (lib (name "BlackBox") (type "KiCad") (uri "${KIPRJMOD}/BlackBox.kicad_sym") (options "") (descr "Verified package pin-number symbols for bench interface")))\n')
    with (P/'BOM.csv').open('w',newline='') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow(['sheet','ref','value','package_rating','population']);w.writerows(b)
