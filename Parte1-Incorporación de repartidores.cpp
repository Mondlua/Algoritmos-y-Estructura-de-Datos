#include <iostream>
#include <string.h>
#include <stdio.h>

using namespace std;
struct Repartidor
{
    int dni;
    char nombre[32];
    char patente[16];
    unsigned zona;
};

int ingresoZona ();
int IngresoDeVehiculos ();
void IngresoDeDatos(char n[], int&d, char p[]);
void burbujeo(Repartidor v[], int t);
void guardar (Repartidor vec[], int cant, FILE* archivo);
int cargarVector(Repartidor v[], FILE *a, int cme);

int main(){
    FILE*motos=fopen("RepMoto.dat","wb");
    FILE*autos=fopen("RepAuto.dat","wb");
    FILE*camiones=fopen("RepCamiones.dat","wb");
    FILE*camionetas=fopen("RepCamioneta.dat","wb");
    if (motos==NULL || autos==NULL || camiones==NULL || camionetas==NULL)
    {
        cout<<"ERROR: No se puede crear un archivo"<<endl;
        return 0;
    }
    
    Repartidor mot [280];
    Repartidor aut [280];
    Repartidor con [280];
    Repartidor cta [280];

    int max [14] [4]={0};
    int veh=0, m=0, a=0, cn=0, ca=0, repartidorxZon=0, mayorZon=0, anterior=0;
    int CantidadDeMotos=0, CantidadDeAutos=0, CantidadDeCamiones=0, CantidadDeCamionetas=0;

    //Inicio
    cout<<"Iniciando programa..."<<endl;
    veh=IngresoDeVehiculos();

    while (veh!=5)
    {
        if (veh==0)
        {
            mot[m].zona=ingresoZona();
            if (max [mot[m].zona-1] [veh] >= 20)
                cout<<endl<<"Ya hay demasiadas motos en la zona "<<mot[m].zona<<endl<<endl;
            else
            {
                max [mot[m].zona-1] [veh]++;
                IngresoDeDatos (mot[m].nombre, mot[m].dni, mot[m].patente);
                m++;
            }
            
        }
        if (veh==1)
        {
            aut[a].zona=ingresoZona();
            if (max [aut[a].zona-1] [veh] >= 20)
            cout<<"Ya hay demasiados autos en esta zona "<<aut[a].zona<<endl<<endl;
            else
            {
                max [aut[a].zona-1] [veh]++;
                IngresoDeDatos(aut[a].nombre, aut[a].dni, aut[a].patente);
                a++; 
            }   
        }
        if (veh==2)
        {
            con[cn].zona=ingresoZona();
            if (max [con[cn].zona-1] [veh] >= 20)
            cout<<"Ya hay demasiados camiones en esta zona "<<con[cn].zona<<endl<<endl;
            else
            {
                max [con[cn].zona-1] [veh]++;
                IngresoDeDatos(con[cn].nombre, con[cn].dni, con[cn].patente);
                cn++;
            } 
        }
        if (veh==3)
        {
            cta[ca].zona=ingresoZona();
            if (max [cta[ca].zona-1] [veh] >= 20)
            cout<<"Ya hay demasiadas camionetas en esta zona "<<cta[ca].zona<<endl<<endl;
            else
            {
                max [cta[ca].zona-1] [veh]++;
                IngresoDeDatos(cta[ca].nombre, cta[ca].dni, cta[ca].patente);
                ca++;
            } 
        }
       veh=IngresoDeVehiculos();
    }   
    cout<<"\n"<<endl;
    for (int j = 0; j < 14; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            repartidorxZon += max [j] [i];
        }
        if (repartidorxZon>anterior)
        {
            anterior=repartidorxZon;
            mayorZon=j;
        }
    repartidorxZon=0;
    CantidadDeMotos+=max [j] [0];
    CantidadDeAutos+=max [j] [1];
    CantidadDeCamiones+=max [j] [2];
    CantidadDeCamionetas+=max [j] [3];
    cout<<"La zona ";
    if (j<9)
    cout<<" ";
    cout<<j+1<<" tiene "<<max [j] [0]<<" repartidores en moto, "<<max [j] [1]<<" en auto "<<max [j] [2]<<" en camiones "<<max [j] [3]<<" en camionetas."<<endl;
    }
    cout<<"\n"<<endl;
    cout<<"La zona mas ocupada por repartidores es "<<mayorZon+1<<endl<<endl;

    if (CantidadDeMotos==0)
        cout<<"No hay motos disponibles."<<endl;
    else
        guardar(mot, m, motos);
    if (CantidadDeAutos==0)
        cout<<"No hay autos disponibles."<<endl;
    else
        guardar(aut, a, autos);
    if (CantidadDeCamiones==0)
        cout<<"No hay camiones disponibles."<<endl;
    else
        guardar(con, cn, camiones);
    if (CantidadDeCamionetas==0)
        cout<<"No hay camionetas disponibles."<<endl;
    else
        guardar(cta, ca, camionetas);
    cout<<endl;
        
    motos=fopen("RepMoto.dat","rb");
    int loaded = cargarVector(mot,motos,m);
    if (loaded>0)
    {
        for (int i = 0; i < loaded; i++)
        {
            cout << "DNI: " << mot[i].dni << endl << "Nombre: " << mot[i].nombre << endl << "Patente: " << mot[i].patente <<endl <<"Zona: " <<mot[i].zona<<endl;
        }
    }
    fclose(motos);

    cin.ignore();
    cin.get();
    return 0;
}

//Funciones

int ingresoZona ()
{
    int z;
    cout<<"\nIngresar zona: ";
    cin>>z;
    while (z < 1 || z > 14)
    {
        cout<<"La zona debe estar comprendida entre 1 y 14 \n";
        cin>>z;
    }
    return z;
}

int IngresoDeVehiculos()
{
    char n[10];
    cout<<"\n Ingrese vehiculo (moto, auto, camion, camioneta) o 5 para finalizar: ";
    cin>>n;
    while (strcmp(n,"camion")!=0 && strcmp(n,"camioneta")!=0 && strcmp(n,"auto")!=0 && strcmp(n,"moto")!=0 && strcmp(n, "5")!= 0)
    {
        cout<<"\nEl vehiculo ingresado no coincide con los disponibles.\n";
        cin>>n;
    }
    if (strcmp(n,"moto")==0)
    {
        return 0;
    }
    if (strcmp(n,"auto")==0)
    {
        return 1;
    }
    if (strcmp(n,"camion")==0)
    {
        return 2;
    }
    if (strcmp(n,"camioneta")==0)
    {
        return 3;
    }
    if (strcmp(n,"5")==0)
    {
        return 5;
    }
    return 5;
}

void IngresoDeDatos(char n[], int &d, char p[])
   {
       cout<<"\nIngrese nombre y apellido: ";
       cin.ignore();
       cin.getline(n,32);
       cout<<"\nIngrese DNI: ";
       cin>>d;
       while (d<2000000 || d>99999999)
       {
           cout<<"El DNI no es valido"<<endl;
           cin>>d;
       }
       cout<<"\nIngrese patente: ";
       cin.ignore();
       cin.getline(p,16);
   }

void guardar (Repartidor vec[], int cant, FILE* archivo)
   {
       if(cant<=0) { fclose(archivo); return; }
       burbujeo(vec, cant);
        for (int j = 0; j < cant; j++)
        {
            fwrite(&vec[j],sizeof(Repartidor),1,archivo);
        }
        fclose(archivo);
   }

void burbujeo(Repartidor v[], int t)
   {
       if(t<=1) return;
       bool cambio;
       do
       {
           cambio=false;
           for (int j = 0; j < t-1; j++)
           {
               if (v[j].dni>v[j+1].dni)
               {
                   Repartidor aux = v[j];
                   v[j]=v[j+1];
                   v[j+1]=aux;
                   cambio=true;
               }
               
           }
           t--;
       } while (cambio);
       
   }

int cargarVector(Repartidor v[],FILE *a, int cme)
{
       if(a==NULL) return 0;
       Repartidor p;
       int i=0;
       while (fread(&p,sizeof(Repartidor),1,a)==1 && i < cme)
       {
           v[i]=p;
           i++;
       }
       return i;
}