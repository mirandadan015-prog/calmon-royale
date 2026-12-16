from pathlib import Path
exec(Path(__file__).with_name('Cena.py').read_text(encoding='utf8'))
# Relevo fora do limite jogável. Integra a copa ao contorno da serra para que a máscara de folhas não vire quadrados nos mips.
model('Serras')
n=237
for k in range(4):
    for j in range(22):
        line=[]
        for i in range(n+1):
            u=i/n if i in (0,n) else (i+uni(-.34,.34))/n
            v=j if j==0 or i in (0,n) else j+uni(-.39,.39)
            d=1000+v*29
            x,y=rot((u-.5)*2*d,d,k*90)
            r=(.5-.5*cos(v*.214))
            z=-.07 if j==0 else r*(126+sin(x*.008+y*.007)*28+sin(x*.018-y*.011)*17+sin(x*.005-y*.016)*28)+uni(-1.9,4.1)
            if i in (0,n):z=-.08 if not j else (.5-.5*cos(j*.214))*(126+sin(x*.008+y*.007)*28+sin(x*.018-y*.011)*17+sin(x*.005-y*.016)*28)
            line.append((440+x,350+y,z))
            if j and i:
                c=sin(x*.023+y*.031)+cos(y*.041-x*.012)+sin(.15*x)
                tint=tone('82aa55',uni(.9,1.12)+.105*c)
                poly([prev[i-1],line[-2],line[-1],prev[i]],'@#MI5_Grama:'+tint)
                if j>=2 and j<=12 and c>.35 and rand.random()<.42:
                    w=uni(9,19)
                    X,Y,Z=line[-1]
                    col='@#MI5_Grama:'+tone('65843f',uni(.87,1.35))
                    base=[(X+w*cos(q*tau/6),Y+w*sin(q*tau/6),Z-4) for q in range(6)]
                    top=[(X+w*.68*cos(q*tau/6),Y+w*.68*sin(q*tau/6),Z+uni(1.8,4.5)) for q in range(6)]
                    for t in range(6):poly([base[t-1],top[t-1],top[t],base[t]],col)
                    poly(top[::-1],col)
        prev=line
save(8,['Serras'])
print('E5 PASS Serra contínua',len(M['f']))
