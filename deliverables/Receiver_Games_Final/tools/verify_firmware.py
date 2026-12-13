#!/usr/bin/env python3
"""Read-only checks on a stock MST-999 image: SHA256, partition table, KERNEL entropy. Never writes the input."""
import sys,hashlib,math,collections,struct
d=open(sys.argv[1],'rb').read(); print('sha256',hashlib.sha256(d).hexdigest(),'size',len(d))
t=d[0x17F00:0x18100]; print('table magic ok' if t[:4]==bytes.fromhex('aabcdefa') else 'TABLE MAGIC MISMATCH')
k=d[0x18100:0x18100+0x27D81E]; c=collections.Counter(k); n=len(k)
print('KERNEL entropy %.5f bits/byte (8.0 = random => encrypted)'%-sum(v/n*math.log2(v/n) for v in c.values()))
