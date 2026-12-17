from pathlib import Path
exec((Path(__file__).resolve().parent.parent/'Etapa5/Materiais.py').read_text(encoding='utf8').split("names=['Reboco'")[0])
if not carregar('M52_Solo'):
    nova('M52_Solo')
    xy=canal(no('WorldPosition',-3900,100),'rg',-3700,100)
    def mask(nome,scale,ch,center,g,y):
        raw=tex('T5_'+nome+'_D',ganho(xy,1./scale,-3500,y),-3270,y)
        return saturate(ganho(soma(canal(raw,ch,-2970,y),-center,-2770,y),g,-2570,y),-2350,y)
    umidade=mask('Grama',15230.,'g',.23,8.,-1760)
    veio=mask('Cascalho',4210.,'r',.235,4.3,-1330)
    areia=mask('Terra',1650.,'r',.29,3.4,-940)
    cobertura=saturate(soma(ganho(mix(umidade,veio,no('Constant',-2090,-1310,r=.39),-1890,-1280),2.4,-1660,-1280),-.37,-1460,-1280),-1260,-1280)
    def pintar(texel,cor,y):
        return par('Multiply',texel,no('Constant3Vector',-1460,y-180,constant=u.LinearColor(*cor,1.)),-1220,y)
    layers=[]
    for j,(k,w) in enumerate([('Terra',154.),('Cascalho',121.),('Grama',137.)]):
        uv=ganho(xy,1/w,-2080,j*1050)
        c,n,o=[tex('T5_'+k+'_'+v,uv,-1840,1050*j+325*i) for i,v in enumerate(['D','N','ORM'])]
        if not j:c=pintar(canal(c,'r',-1590,0),(.55,.429,.373),0)
        if j==1:c=pintar(c,(.77,.86,.92),1050)
        if j==2:c=mix(pintar(c,(1.19,.698,1.445),2140),pintar(c,(.56,.616,1.315),2490),umidade,-880,2120)
        layers.append((c,n,o))
    def combinar(i):
        y=i*500
        return mix(mix(layers[0][i],layers[1][i],areia,-620,y),layers[2][i],cobertura,-350,y)
    cor=combinar(0)
    cinza=par('DotProduct',cor,no('Constant3Vector',-380,-350,constant=u.LinearColor(.24,.62,.14,1.)),-110,-350)
    veludo=mix(cor,cinza,no('Constant',-70,-670,r=.33),172,-214)
    detalhe=canal(tex('T5_Cascalho_D',ganho(xy,.011,-860,-700),-655,-700),'r',-423,-720)
    contraste=soma(ganho(detalhe,.98,-204,-730),.642,120,-740)
    terminar(par('Multiply',veludo,contraste,402,-267),M.MP_BASE_COLOR)
    terminar(link(combinar(1),no('Normalize',-140,480)),M.MP_NORMAL)
    packed=combinar(2)
    terminar(canal(packed,'r',-100,800),M.MP_AMBIENT_OCCLUSION)
    terminar(canal(packed,'g',-100,1060),M.MP_ROUGHNESS)
    salvar()
u.log('E5 PASS campo')
