namespace CRRota
{
struct FNo6
{
    FVector2D XY;
    TArray<int32> Vizinhos;
};
static const TArray<FNo6>& Rede()
{
    static const TArray<FNo6> Nos=[]()
    {
        static const int16 Arestas[][4]={
#include "CRRuas6.inl"
        };
        TMap<FIntPoint,int32> Indice;
        TArray<FNo6> Lista;
        auto Usar=[&](int X,int Y)
        {
            FIntPoint Chave(X,Y);
            if(auto* N=Indice.Find(Chave))return *N;
            int Id=Lista.AddDefaulted();Lista[Id].XY=FVector2D(X*100,Y*100);Indice.Add(Chave,Id);return Id;
        };
        for(const auto& A:Arestas)
        {
            int I=Usar(A[0],A[1]),J=Usar(A[2],A[3]);Lista[I].Vizinhos.Add(J);Lista[J].Vizinhos.Add(I);
        }
        return Lista;
    }();
    return Nos;
}
static void Trajeto(FVector2D P,FVector2D Q,TArray<FVector2D>& Res)
{
    Res.Reset();
    const auto& N=Rede();
    auto Perto=[&](FVector2D L)
    {
        int Melhor=-1;double Min=FMath::Square(6800.);
        for(int I=0;I<N.Num();I++){double D=(N[I].XY-L).SizeSquared();if(D<Min){Melhor=I;Min=D;}}
        return Melhor;
    };
    int A=Perto(P),B=Perto(Q);
    if(A<0||B<0||A==B||(P-Q).Size()<1720.)return;
    struct FPasso6{int Id;double Est;bool operator<(const FPasso6& Outro)const{return Est<Outro.Est;}};
    TArray<double> G;G.Init(1e12,N.Num());G[A]=0;
    TArray<int> Pai;Pai.Init(-1,N.Num());
    TArray<FPasso6> Fila;Fila.HeapPush(FPasso6{A,0});
    auto H=[&](int I){return (N[I].XY-N[B].XY).Size();};
    while(Fila.Num())
    {
        FPasso6 V;Fila.HeapPop(V,EAllowShrinking::No);int I=V.Id;
        if(I==B)break;
        if(V.Est>G[I]+H(I)+.1)continue;
        for(int J:N[I].Vizinhos)
        {
            double Alt=G[I]+(N[I].XY-N[J].XY).Size();
            if(Alt>=G[J])continue;
            G[J]=Alt;Pai[J]=I;Fila.HeapPush(FPasso6{J,Alt+H(J)});
        }
    }
    if(Pai[B]==-1)return;
    for(int I=B;I!=-1;I=Pai[I])Res.Add(N[I].XY);
    for(int I=0;I<Res.Num()/2;I++)Res.Swap(I,Res.Num()-1-I);
}
}
