#!/usr/bin/env python3
"""Re-run firmware analysis (read-only on the input). Usage: analyze_firmware.py FW.bin OUTDIR
Needs: python3, and fsck.cramfs (util-linux) for cramfs verify/extract. Works in Termux/Linux."""
import sys,os,struct,zlib,hashlib,re,math,collections,subprocess
fw,out=sys.argv[1],sys.argv[2]
d=open(fw,'rb').read()
HDR=0x100  # 256-byte header (random-looking, likely signature); flash offset = file offset - 0x100
print('size',len(d),hex(len(d)),'sha256',hashlib.sha256(d).hexdigest())
# --- partition table: magic aabcdefa, count, 24-byte entries (name[9], size[3], used[4], off[4], flags[4]) big-endian
t=d.find(bytes.fromhex('aabcdefa'),HDR+0x10000)
cnt=d[t+4];parts=[]
for i in range(cnt):
    e=d[t+5+24*i:t+29+24*i]
    name=e[:9].rstrip(b'\0').decode()
    size=int.from_bytes(e[9:12],'big');used=int.from_bytes(e[12:16],'big');off=int.from_bytes(e[16:20],'big');fl=int.from_bytes(e[20:24],'big')
    parts.append((name,off,size,used,fl))
print('table at file',hex(t))
for p in parts: print('%-7s flash_off=0x%06x size=0x%06x used=0x%06x flags=0x%08x file_off=0x%06x'%(p+(p[1]+HDR,)))
pd=os.path.join(out,'partitions');os.makedirs(pd,exist_ok=True)
for n,off,size,used,fl in parts:
    seg=d[HDR+off:HDR+off+(used if used else size)]
    if n=='DATA': seg=d[HDR+off:]  # image is truncated inside DATA
    if len(seg)==0: continue
    open(os.path.join(pd,n+'.bin'),'wb').write(seg)
# --- entropy of each partition
def ent(b):
    c=collections.Counter(b);n=len(b);return -sum(v/n*math.log2(v/n) for v in c.values())
for n,off,size,used,fl in parts:
    f=os.path.join(pd,n+'.bin')
    if os.path.exists(f): b=open(f,'rb').read();print('entropy',n,round(ent(b),3))
# --- ROOT cramfs
r=os.path.join(pd,'ROOT.bin')
print(subprocess.run(['fsck.cramfs',r],capture_output=True,text=True).stdout.strip())
rd=os.path.join(out,'rootfs')
if not os.path.exists(rd): subprocess.run(['fsck.cramfs','--extract='+rd,r],capture_output=True)
# --- DATA minifs: zlib entries
dd=os.path.join(out,'data_minifs');os.makedirs(dd,exist_ok=True)
data=open(os.path.join(pd,'DATA.bin'),'rb').read()
names={0:'PT_satellite_list'}
pos=0
for m in re.finditer(rb'\x78\x9c',data):
    o=m.start()
    if o<pos: continue
    try:
        z=zlib.decompressobj();x=z.decompress(data[o:]);used=len(data)-o-len(z.unused_data)
    except Exception: continue
    if len(x)<64: continue
    pos=o+used
    nm='entry_%06x'%(o)
    if o>=0x10: 
        h=data[max(0,o-24):o]; mm=re.search(rb'([A-Za-z_]{3,16})\x00',h)
        if mm: nm=mm.group(1).decode()
    if o<8: nm='PT_satellite_list'
    open(os.path.join(dd,nm+'.bin'),'wb').write(x);print('DATA zlib @0x%x used=%d out=%d -> %s'%(o,used,len(x),nm))
