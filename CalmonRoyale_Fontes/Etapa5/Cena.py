from pathlib import Path
import json,sys
out=Path(__file__).resolve().parent;old=out.parent/'Etapa4'
exec((old/'Lugares.py').read_text(encoding='utf8'))
base=json.loads((old/'Mundo.json').read_text(encoding='utf8'))
models=base['models']
models.update(json.loads((old/'Acabamento.json').read_text(encoding='utf8')))
def save(n,names):
    data={k:models[k] for k in names}
    for k,v in data.items():
        assert v['f'] and all(len(a)==18 and 0<=a[0]<len(v['m']) for a in v['f'])
        print(k,len(v['f']),len(v['b']))
    (out/f'F{n}.json').write_text(json.dumps(data,ensure_ascii=False,separators=(',',':'),allow_nan=False),encoding='utf8')
def select(k):
    global M,L
    M=models[k];L=2
def praca():
    select('Praca')
    M['f']=[a for a in M['f'] if a[0]!=2]
    M['m'].pop()
    for i in range(10):
        x=i*6.5-29.25
        box(x,18,.153,5.7,4.47,.032,'Pedra')
        for j in (-1,1):
            box(x+j*2.75,18,.18,.13,4.36,.032,iv);box(x,18+j*2.12,.18,5.55,.12,.032,iv)
        for j in range(4):
            u,v=rot(.51,.51,90*j)
            box(x+u,18+v,.185,1.18,.32,.023,iv,45+j*90)
    for i in range(3):
        pole(0,7,.116,.052+i*.018,8.16-i*.35,['Pedra',iv,'Pedra'][i],60)
    for i in range(32):
        a=i*tau/32;u,v=rot(6.65,0,i*360/32)
        box(u,7+v,.216,.87,.87,.029,iv if i%2 else '34766e',45+i*360/32)
    for i in range(16):
        a=i*tau/16
        def pt(t,r):return (r*cos(t),7+r*sin(t),.216)
        poly([pt(a,.52),pt(a+.158,2.38),pt(a,5.7 if i%2==0 else 3.9)],iv)
        poly([pt(a,.52),pt(a,5.7 if i%2==0 else 3.9),pt(a-.158,2.38)],'28817c')
    pole(0,7,.212,.02,.63,gold,22)
    for x in [-31,31,-22,22]:
        pole(x,-5,.1,.274,1.41,green,12)
        pole(x,-5,.33,.08,1.27,lime,12)
        for i in range(5):flower(x+.83*cos(i*1.26),-5+.83*sin(i*1.26),.41)
if __name__=='__main__' and sys.argv[1]=='0':
    praca();save(0,['Praca'])
