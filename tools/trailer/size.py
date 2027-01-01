# size.py W H: the strip between the black bars of a W by H film (1 to 2.39), drawn 6 per cent too wide on every axis so that nothing new is seen at its edge: prints "w h seen", for --size and FILMSEEN
import sys
W,H=int(sys.argv[1]),int(sys.argv[2]); WIDE=1.06; bar=round((H-W/2.39)/2); h=H-2*bar
w=round(W*WIDE/2)*2; k=round(h*WIDE/2)*2; print(w,k,'%.5f'%(k/H))
