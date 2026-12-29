from pathlib import Path
import argparse, ctypes, hashlib
from unicorn import Uc, UC_ARCH_M68K, UC_MODE_BIG_ENDIAN, UC_PROT_READ, UC_PROT_EXEC, UC_HOOK_CODE
from unicorn import m68k_const as reg
parser = argparse.ArgumentParser(description='Offline Black Box security-handler replay')
parser.add_argument('bin', type=Path)
b = parser.parse_args().bin.read_bytes()
assert len(b) == 524288
assert hashlib.sha256(b).hexdigest()=="96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc"
STOP=0x7ff00
class Fixture:
 def __init__(self):
  m=self.m=Uc(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN)
  m.ctl_set_cpu_model(reg.UC_CPU_M68K_M68020)
  m.mem_map(0,0x80000,UC_PROT_READ|UC_PROT_EXEC)
  m.mem_write(0,b)
  self.ram=ctypes.create_string_buffer(65536)
  for base in (0xff0000,0xffff0000):
   m.mem_map_ptr(base,65536,7,ctypes.addressof(self.ram))
  self.events=[]; self.sent=[]
  m.hook_add(UC_HOOK_CODE,self.hook)
 def read(self,a,n=1): return int.from_bytes(self.m.mem_read(0xff0000+(a&65535),n),"big")
 def put(self,a,v,n=1): self.m.mem_write(0xff0000+(a&65535),v.to_bytes(n,"big"))
 def stub_return(self,m):
  sp=m.reg_read(reg.UC_M68K_REG_A7)
  pc=int.from_bytes(m.mem_read(sp,4),"big")
  m.reg_write(reg.UC_M68K_REG_A7,sp+4)
  m.reg_write(reg.UC_M68K_REG_PC,pc)
 def hook(self,m,pc,size,u):
  if pc==0x61510:
   self.sent.append(m.reg_read(reg.UC_M68K_REG_D0)&255)
   self.stub_return(m)
  elif pc in (0x61bde,0x5fe4c,0x63cc6): # message queue or completion boundary
   self.events.append((pc,m.reg_read(reg.UC_M68K_REG_D0)&255))
   self.stub_return(m)
 def run(self,pc,end=STOP,d0=0):
  m=self.m
  m.reg_write(reg.UC_M68K_REG_SR,0x2700)
  for rn in (reg.UC_M68K_REG_D0,reg.UC_M68K_REG_D1,reg.UC_M68K_REG_D2,reg.UC_M68K_REG_D3,reg.UC_M68K_REG_D4,reg.UC_M68K_REG_D5,reg.UC_M68K_REG_D6,reg.UC_M68K_REG_D7):m.reg_write(rn,0)
  m.reg_write(reg.UC_M68K_REG_D0,d0)
  m.reg_write(reg.UC_M68K_REG_A7,0xffdfe0)
  m.mem_write(0xffdfe0,STOP.to_bytes(4,'big'))
  m.emu_start(pc,end,count=10000)
  assert m.reg_read(reg.UC_M68K_REG_PC)==end,hex(m.reg_read(reg.UC_M68K_REG_PC))
  return m.reg_read(reg.UC_M68K_REG_D0)
 def request(self,frame):
  self.events.clear();self.sent.clear()
  self.m.mem_write(0xffb318,bytes([len(frame)])+bytes(frame))
  self.put(0xb35a,0xffb318,4); self.put(0xb35e,0xffb318+len(frame)+1,4)
  self.run(0x23be8,d0=frame[3])
  result=self.events.copy()
  if result==[(0x61bde,0x32)]:
   self.run(0x3ad9c,d0=0x67)
  return result,bytes(self.sent).hex(' ')

# Synthetic challenge/response words, not a PCM's live credentials.
f = Fixture()
f.run(0x62590)
assert (f.read(0xa236), f.read(0xa235), f.read(0xb3d8,4)) == (0,0,1600)
# Model the QSPI completion descriptor and two returned data words.
for address,value,width in [
    (0xc13e,0x22316,4),(0xc142,0xff9800,4),(0xc146,0x2240a,4),
    (0xc150,2,1),(0xace0,0xffc13a,4),
    (0xfd02,0x53f2,2),(0xfd04,0x1234,2),(0xfd06,0xabcd,2)
]:
    f.put(address,value,width)
f.run(0x5eb86)
assert (f.read(0x9800,2),f.read(0x9802,2),f.read(0x9804,2)) == (0x53f2,0x1234,0)
print("PASS: QSPI completion copies two words, expected key then seed")
# Simulate the worker's real ready-bit write; no SPI device emulation.
f.put(0xc4c3,0x20)
def check(payload, expected, pending, authorized, attempts=None):
    events, staged = f.request(bytes.fromhex("6c10f0"+payload))
    if isinstance(expected,int):
        assert (0x5fe4c,expected) in events, (payload, events)
    else:
        assert staged == expected, (payload, events, staged)
    assert f.read(0xa235) == pending
    assert f.read(0xa236) == authorized
    if attempts is not None:
        assert f.read(0xa1ee) == attempts
    print("PASS:",payload, "->", expected, "pending",pending,"authorized",authorized)

check("2701","01 37",0,0)
f.put(0x9d6e,1600,2)
check("270253f2",0x22,0,0)
check("2701","01 12 34",1,0)
check("27020000","02 35",0,0,1)
check("2701","01 12 34",1,0)
check("27020000","02 36",0,0,0)
assert f.read(0xb3d8,4) == 1600 and f.read(0xb3d6,2) == 1600
check("2701","01 37",0,0)
f.put(0x9d6e,3200,2)
check("2701","01 12 34",1,0)
check("270253f2","02 34",0,1)
assert f.read(0xb3fa,2) == 800 and f.read(0xa804) == 1
check("2701","01 00 00",0,1)
check("27020000","02 34",0,1)
f.run(0x65e38,d0=0)
assert f.read(0xa236) == 0
print("PASS: authorization setter clears normal-session flag")
