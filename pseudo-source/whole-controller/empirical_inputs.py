"""Explicit provisional empirical input projection; never force observed outputs."""
import csv
from decimal import Decimal, ROUND_HALF_UP
from hashlib import sha256
from pathlib import Path
from dual_bin import Stimulus

# Virtual input protocol tags, NOT PCM RAM or register addresses.
TAGS={'10000':('tps_voltage_observed',Decimal(255)/5),
      '10001':('map_kpa_observed',Decimal('2.5')),
      '10002':('nb_o2_reported',Decimal('0.226')),
      '10003':('battery_v_observed',Decimal(10))}
PROFILE='provisional_tps_5v_map_0.4kpa_o2_4.42mv_battery_0.1v'
def encode(value,gain):
    v=Decimal(value)
    if not v.is_finite():raise ValueError('nonfinite observation')
    n=int((v*gain).to_integral_value(rounding=ROUND_HALF_UP))
    if not 0<=n<=255:raise ValueError('observation outside provisional ADC range')
    return n
def load(path,period_us=10000,limit=160,start_sample=None):
    if period_us<=0 or limit<=0:raise ValueError('positive period and limit required')
    path=Path(path)
    with path.open(newline='') as f:
        rows=list(csv.DictReader(f))
    if start_sample is not None:
        rows=[r for r in rows if int(r['sample'])>=start_sample]
    if not rows:raise ValueError('empty empirical window')
    absolute=[int(Decimal(r['elapsed_s'])*1000000) for r in rows]
    if any(b<=a for a,b in zip(absolute,absolute[1:])):raise ValueError('nonmonotonic timestamps')
    times=[x-absolute[0] for x in absolute]
    stream=[]; source=[]; i=0
    for n in range(limit):
        t=n*period_us
        if t>times[-1]:break
        while i+1<len(rows) and times[i+1]<=t:i+=1
        age=t-times[i]
        if age>500000:break # do not silently hold stale data
        row=rows[i]
        payload=tuple((tag,encode(row[key],gain)) for tag,(key,gain) in TAGS.items())
        stream.append(Stimulus(n,t,payload))
        source.append({'sample':int(row['sample']),'age_us':age,'elapsed_s':row['elapsed_s']})
    return tuple(stream),{'file':path.name,'sha256':sha256(path.read_bytes()).hexdigest(),
                          'profile':PROFILE,'grid_us':period_us,'source':source,
                          'unused_observations':['rpm','cts','mat','baro','vss'],
                          'assumptions':['not verified historical ADX conversion','zero-order hold',
                                         'no REF pulse synthesis','no coolant/mux inversion',
                                         'no forced controller outputs','not actual scheduler timing']}
