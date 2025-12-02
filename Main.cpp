#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <fstream>
#include <time.h>
#include <locale.h>
#include <cmath>
#include <iomanip>
using namespace std;


//Variables globales
clock_t t_ini, t_fin;
double secs;
int i=0, j=0, k=0, l=0;
int ciclo=0;
int n=5;
int aux = 0;
int numero = 0;
int opcion = 0;
int contador = 0;
int cn=0;
int lugar = 0;
int guardacn =0;
int numDuplicar = 0;
int inferior=0; 
int superior=n;
int buscar = 0;
int izq=0, der=0, pivote=0;   
int temporal =0;
int limite_izq=0; int limite_der=0; // limite_izq = 0, limite_der = n-1
int numMayor = 0;
int arreglo [1000] = {0};
int meses = 0;
float resultado = 0.0;
float montoapagar = 0.0;
float dividendo = 0.0;
float divisor = 0.0;
float mensualidad = 0.0;
float monto = 0.0; 
float capital = 0.0;
float tasa = 0.0;
float tiempo = 0.0;  //El tiempo es en años y meses
float capitalFinal =0.0;


//Banderas
int bencontro = 0;
int bdatos = 0;
int bordenados = 0;
int	bexiste = 0;
int flag_guardar=0;


//Manejo de archivos
string nombreArchivoE;      //nombre del archivo de entrada
string nombreArchivoS;     //nombre del archivo de salida


//Estructuras de manejo de archivos
struct Entrada {           
	int valor;
} entrada;

struct Salida {          
	int valor;
} salida;


//Prototipos
bool validarRango();
bool validarNegativo();
int menu ();
int captura (); 
int archivo ();
int impresion ();
int busquedaSec ();
int busquedaDuplicados ();
int burbujaMenMay ();
int burbujaMayMen ();
int guardarArchivo ();
void busquedaBin();
int busquedaBinaria();
void ordenamientoQuick(); 
void quickSort (int arreglo[], int limite_izq, int limite_der);
void identificar_mayor(int arreglo[], int i, int n);
void coformar_arbol(int arreglo[], int n);
int datosPrestamo ();
int calcInteresPrestamo ();
int impPagoPrestamo ();
int datosInversion ();
int calcInteresInversion ();
int impPagoInversion ();
int menu ();
int calculoIntCompuesto ();
int calculoIntSimple ();
int calculoCuotaMensual ();	
int impPagosMensuales ();


bool validarNegativo(){
	for (int i = 0; i < n; i++) {
        if (arreglo[i] < 0) {
            return true;
        }
    }
    return false;
}

bool validarRango() {
    for (int i = 0; i < n; i++) {
        if (arreglo[i] < 1000 || arreglo[i] > 250000) {
            return true;
        }
    }
    return false;
}


//Captura de datos
int captura (){
	cout<<"\nTeclee 5 números separados por un espacio \n";
	for (i=0; i<n; i++){
	    cin>>arreglo [i];
	}
	bdatos = 1;
	return (0); 
}


//Impresion de datos
int impresion (){
	//cout<<"\nLos datos guardados son: \n";
	for (k=0; k<n; k++){
		cout<<arreglo [k]<<"  ";
	} 
	cout<<endl;
	//system ("pause");
	return (0);
}


int busquedaSec (){
	impresion ();
	cout<<"\nTeclee un número a buscar: ";
	cin>>numero;
	for (i=0; i<n; i++)	{
		if (arreglo [i] == numero){
			cout<<"\n El número "<<numero<<"  se encontró en la localidad "<<i+1<<endl;   
			bencontro = 1;
			i = n;
		}
	}
	if (bencontro == 0){
		cout<<"\nNo se encontro el número "<<numero<<endl;
	}
	system ("pause");
	return (0);
}

int busquedaDuplicados (){
	impresion ();
	contador = 0;
	cout<<"\nTeclee un número a buscar si esta duplicado: ";
	cin>>numero;
	for (i=0; i<n; i++)	{
		if (arreglo [i] == numero){
			cout<<"\n El número "<<numero<<"  se encontró en la localidad "<<i+1<<endl;   
			bencontro = 1;
			contador++;
		}
	}
	if (bencontro == 0){
		cout<<"\nNo se encontro el número "<<numero<<endl;
	}
	if (contador > 0){
		cout<<"\nEl numero "<<numero<<" se encontro "<<contador<<" veces "<<endl;
	}
	system ("pause");
	return (0);
}


int burbujaMenMay (){
	impresion ();
	for (i=0; i<n-1; i++){
		for (j=i; j<n; j++){
			if  (arreglo [i]  > arreglo [j]) {
	    		aux = arreglo [i];
        		arreglo[i] = arreglo [j];
        		arreglo[j] = aux;
			}
		}
		//cout<<"\nPasada "<<i+1<<" : ";
		//impresion ();
	}
	cout<<"\nLos datos ordenados \n";
	impresion ();
	system ("pause");
	bordenados = 1;
	return (0);
}


int burbujaMayMen (){
	for (i=0; i<n-1; i++){
		for (j=i; j<n; j++){
			if  (arreglo [i]  < arreglo [j]) {
	    		aux = arreglo [i];
        		arreglo[i] = arreglo [j];
        		arreglo[j] = aux;
			}
		}
	}
	impresion ();
	system ("pause");
	bordenados = 1;
	return (0);
}


// lectura del archivo 
//  lee los numeros contenidos en el archivo y los copia en el arreglo "arreglo" 
//  Se dejan los numeros en un arreglo llamado "arreglo" para que las funciones puedan trabajar con ellos
int archivo(){
	FILE *archivo1;                                  //Crea un apuntador de archivo, utilizando en la función fopen, el apuntador se le asigná el llamado al archivo
    cout<<"\n Teclea el nombre del archivo de entrada (sin espacio, ni caracteres especiales):   ";
	cin>>nombreArchivoE;
	nombreArchivoE+= ".txt";						 	// Se le agrega al nombre del archivo la extension ".txt" 
	archivo1 = fopen(nombreArchivoE.c_str(), "r");   // Se abre el archivo de modo lectura  
	if(archivo1== NULL ){                       
	    cout<<"\n No se puede abrir el archivo "; 
	    exit (1);
	}                                   
	else{
	  	cout<<"\n Se abrio el archivo "<<nombreArchivoE.c_str()<<"  correctamente";
    }
    	
    //Lee el archivo y copia los numeros contenidos en el archivo en el arreglo "arreglo"   
    cn = 0;
	while (fscanf(archivo1, "%i", &entrada.valor) == 1) {
	    arreglo[cn] = entrada.valor;
	    cn++;
	}


	cout<<"\n\nSe ha generado el arreglo con los datos del archivo de entrada";	
	cout<<"\n\nLa cantidad de numeros contenidos en el arreglo son:  "<<cn<<"\n\n";
	n=cn;
	fclose(archivo1);                             //cierra el archivo de entrada
	impresion ();
	system ("pause");
	bdatos = 1;
	return(0);
}


//Copia la arreglo ordenada en el archivo de salida
int guardarArchivo(){
	FILE *archivo2;                                         //Crea un apuntador de archivo, utilizando en la función fopen, el apuntador se le asigná el llamado al archivo
//    cout<<"\n\n Teclea el nombre del archivo de salida (sin espacios, ni caracteres especiales):   ";
//	cin>>nombreArchivoS;
    nombreArchivoS = "gutierrezfrias";
	nombreArchivoS+= ".txt";						 		// se agrega la extension ".txt"
	archivo2 = fopen(nombreArchivoS.c_str(), "w");		    // se abre el archivo de modo escritura 
	if(archivo2== NULL ){
		cout<<"\nNo se puede guardar el archivo ";
		exit(1);
    }
	else{
		cout<<"\n Se guardo el archivo  "<<nombreArchivoS.c_str()<<"  correctamente\n";
    }

    cout<<"\n\nGuarda los numeros contenidos en el arreglo en archivo";
    guardacn=0;
    for (i=0; i<n; i++) {
        salida.valor=arreglo[i];
        fprintf(archivo2, "%i\n", salida.valor);
        guardacn++;
    }
    
    cout<<"\n\nTotal de números guardados en el segundo archivo son: "<<guardacn;
    cout<<"\n\n";
    flag_guardar=1;
	fclose(archivo2);
}


int duplicarNum (){
	bexiste = 0;
	if (bdatos == 1){
		if (bordenados == 1){
			impresion ();
			cout<<"\nTeclee el numero a duplicar ";
			cin>>numDuplicar; 
			for (i=0;  i < n;  i++){
      			if (numDuplicar == arreglo[i]){
            		lugar= i;
            		bexiste = 1;
      			}
			}
			if (bexiste == 1){
				n++;
				//corrimiento
				cout<<"\nvalor n: "<<n<<" ";
				for (j=n; lugar<j; j--) {
      				arreglo [j] = arreglo[j-1]; 
				}	
			}
			else {
				cout<<"\nEl numero no se encuentra en el arreglo, no se puede duplicar\n";	
			}
		}	
		else {
			cout<<"\nLos datos no estan ordenados \n"; 
			system ("pause");
		}
	}
	else {
		cout<<"\nNo hay datos para procesar\n";
	}
	impresion ();
	system ("pause");
	return (0);
}


// -- Metodo de Busqueda Binaria -- //
void busquedaBin(){
	cout<<"\nTeclee el número a buscar en el arreglo :   ";
	cin>>buscar;
	busquedaBinaria();             //Se requiere el prototipado de la funcion porque esta despues de la funcion que la llamó
    if (arreglo[i] == buscar){
        cout<<"El valor  "<<buscar<<"  se encuentra en la posicion "<<i + 1;
    }
    else {
        cout<<"No se encontra el  valor  "<<buscar<<"  en el arreglo\n";
    }
} 


int busquedaBinaria(){
	inferior=0, superior=n;
    while (superior >= inferior){
        i = (inferior + superior) / 2;
        if (arreglo[i] == buscar){
             return i;
        }
        else {
            if (buscar < arreglo [i]){
                superior = i-1;
            }
            else{
                inferior = i+1;
            }
    	}
    }
    return (0);
}


//Llama a la función de quickSort
void ordenamientoQuick() {
    quickSort (arreglo, 0, n-1);             //Se requiere el prototipado de la funcion porque esta despues de la funcion que la llamó
} 


void quickSort (int arreglo[], int limite_izq, int limite_der){
	
    izq = limite_izq;
    der = limite_der;
    pivote = arreglo[(izq + der)/2];
    do{
        while (arreglo [izq] < pivote && izq < limite_der){
        	izq++;	
		}
        while (pivote < arreglo[der] && der > limite_izq){
        	der--;
		}
        if (izq <= der){
            temporal = arreglo[izq];
            arreglo[izq] = arreglo[der];
            arreglo[der] = temporal;
            izq++;
            der--;
        }
    }while(izq <= der);    
    
    if(limite_izq < der){
		quickSort(arreglo, limite_izq, der);
	}
    if(limite_der > izq){
		quickSort(arreglo, izq, limite_der);
	}
}


//metodo de flotacion
int flotacion (){
	for (i=0; i < n-1;  i++){ 
    //Intercambio
    	for (j=0;  j<n-1; j++){
        	if (arreglo[j] > arreglo[j+1]) {
            	numMayor = arreglo[j];
            	arreglo[j] = arreglo[j + 1];
            	arreglo[j + 1] = numMayor;
        	}      
    	}	
//    	cout<<"\nPasada "<<i+1<<" observe los intercambios ";
		impresion ();   
	}	
 return (0);
}


int seleccion (){
	int min = 0;
    cout<<endl;
    for (i=0; i<n-1; i++) {
        min=i;
        for(j=i+1; j<n; j++){
            if(arreglo[min] > arreglo[j]){
                min=j;
            }
        }
        cout<<"\nSe selecciona el numero menor: "<<arreglo[min]<<"  y coloca en la posiscion: "<<i+1;
        cout<<"\nel numero que estaba en la posicion "<<i+1<<" pasa a donde estaba el numero menor";
        aux=arreglo[min];
        arreglo[min]=arreglo[i];
        arreglo[i]=aux ;
        cout<<endl;
        impresion ();
    }
    return (0);
}


//Metodo de ordenamiento INSERCIÓN
int insercion(){
    // Implementación clásica del ordenamiento por inserción
    for (int i = 1; i < n; i++) {
        int k = arreglo[i];   // Elemento actual a insertar
        int j = i - 1;
        // Desplazar elementos mayores a la derecha
        while (j >= 0 && arreglo[j] > k) {
            arreglo[j + 1] = arreglo[j];
            j--;
         }
        arreglo[j + 1] = k; // Insertar en la posición correcta
        //cout<<"\nPasada "<<i;
        impresion ();
    }
	return (0);
}


// Funcion que identifica el número mayor de todo el arreglo  
// El arreglo lo trabaja como si fuera un arbol
void identificar_mayor(int arreglo[], int i, int n) {
	  int izq, der, masgrande, auxiliar;
	  izq = 2 * i;
	  der = (2 * i + 1);
	  if((izq <= n) && arreglo[izq] > arreglo[i])
	    	masgrande = izq;
	  else
	    	masgrande = i;
	  if((der <= n) && (arreglo[der] > arreglo[masgrande]))
	    	masgrande = der;
	  if(masgrande != i){
	      auxiliar = arreglo[i];
	      arreglo[i] = arreglo[masgrande];
	      arreglo[masgrande] = auxiliar;
	      identificar_mayor(arreglo, masgrande, n);
	   }
	   cout<<endl; 
	    for(i=0; i<n; i++){
   	   		cout<<arreglo[i]<<"  ";
   		}
}
 
//Función que va conformando el arbol y llama a la funcion para identificar el nodo mayor 
void conformar_arbol(int arreglo[], int n) {
  	for(int k = n/2; k >= 0; k--) {
      identificar_mayor(arreglo, k, n);
    }
}
 
//Llama al metodo de ordenamiento HeapSort
//void ordenamiento(int arreglo[], int n) {
void ordenamiento() {	
	conformar_arbol(arreglo,n);
	int i, temp;
	for (i = n-1; i >= 1; i--) {
	    temp = arreglo[i];
	    arreglo[i] = arreglo[0];
	    arreglo[0] = temp;
	    identificar_mayor(arreglo, 0, i-1);
    }
    bordenados = 1;
    impresion();
}




//*** Cambios al programa
// Captura de los datos para el prestamo
//   Todos los prestamos serán con el mismo tiempo y la tasa de interes  
int datosPrestamo () {
	if (bdatos == 1){
	//	cout<<"\nTeclee el monto a pedir presetado:  ";
	//	cin>>capital;
		cout<<"\nTeclee la tasa de interes que va a ser igual para todos los prestamos :  ";
		cin>>tasa;
		tasa = tasa/100;
		cout<<"\nTeclee el tiempo que pide el credito en años, que va a ser igual en todos los prestamos :  ";
		cin>>tiempo;
	//	cout<<"\nTeclee cinco montos a pedir prestamo ";
	//	for (i=0; i<5; i++){
	//		cout<<"\nMonto "<<i+1;
	//		cout<<"\nTeclee el monto a pedir presetado:  ";
    //		cin>>arreglo [i];
	//	}
	}else {
		cout<<"\n Se necesita primero leer datos del archivo\n";
	}	
	return (0);
}


int calcInteresPrestamo() {
	if (n == 0) {
		cout << "\nNo hay datos para procesar.\n";
		return 0;
	}

	double factor = pow(1 + tasa, tiempo); // Se calcula una sola vez

	cout << "\n Credito\tTiempo\tTotal a Pagar\n";
	for (int i = 0; i < n; i++) {
		double montoFinal = arreglo[i] * factor;
		printf("%10d\t%6.1f\t%14.2f\n", arreglo[i], tiempo, montoFinal);
	}

	system("pause");
	return 0;
}


//Solicita los datos de la inversion
int datosInversion (){
	// Captura de datos para la inversion		
	cout<<"\nTeclee la tasa de interes:  ";
	cin>>tasa;
	tasa = tasa/100;
	cout<<"\nTeclee el tiempo que pedir� el credito en a�os:  ";
	cin>>tiempo;
	return (0);
}


//Impresion de los dato de la inversion
int impPagoInversion (){
	
	cout << "\n Credito\tTiempo\tMonto de Interes\tTotal Pagar\n";
	
	for(int i=0;i<n;i++){
		monto = arreglo[i] * tasa * tiempo;
		float total = arreglo[i] + monto;
		printf("%d\t\t%6.0f\t%12.2f\t%12.2f\n", arreglo[i], tiempo, monto, total);
	}
	return (0);
}


//Esta función calcula e imprime los interes cuando se pide un prestamo con tasa variable
int calculoIntCompuesto () {
	cout<<"\nPrestamo con Interes compuesto";
	datosPrestamo ();
	calcInteresPrestamo ();
	return (0);
}


int calculoIntSimple (){
 	cout<<"\nPrestamo con Interes Fijo";
 	datosInversion ();
 	impPagoInversion ();
 	return (0);
}	


int calcPagosMensuales (){
	resultado = 0.0;
	dividendo = 0.0;
	divisor = 0.0;
	for (i=0; i<tiempo; i++){
		dividendo = 1 + tasa;
	}
	dividendo = dividendo * tasa;
	for (i=0; i<tiempo; i++){
		divisor = 1 + tasa;
	}
	divisor = divisor - 1;
	resultado = dividendo / divisor;
	meses = tiempo * 12;
//	for (i=0; i<n; i++){
//		montoapagar = resultado * arreglo [i];
//		mensualidad = montoapagar / meses;
	impPagosMensuales ();
//	}
	return (0);
}


//*** Cambios al programa
int impPagosMensuales () {
    float tasaMensual = tasa / 12;
    int totalMeses = tiempo * 12;

    cout << "\n Credito\t Tiempo\t Mensualidad\t Total Pagar\n";

    for (i = 0; i < n; i++) {
        float P = arreglo[i];
        float mensualidad = 0.0;
        float montoapagar = 0.0;

        if (tasaMensual == 0) {
            // Inter�s cero: pago fijo simple
            mensualidad = P / totalMeses;
        } else {
            // F�rmula de pago mensual con inter�s compuesto
            float numerador = P * tasaMensual * pow(1 + tasaMensual, totalMeses);
            float denominador = pow(1 + tasaMensual, totalMeses) - 1;
            mensualidad = numerador / denominador;
        }

        montoapagar = mensualidad * totalMeses;

        // Mostrar resultados
        printf("%10.2f\t%6.0f\t%12.2f\t%12.2f\n", P, tiempo, mensualidad, montoapagar);
    }

    system("pause");
    return 0;
}



int calculoCuotaMensual (){	
 	cout<<"\nPrestamo pago a mensualidades";
 	datosPrestamo ();
 	calcPagosMensuales ();
 	return (0);
}



int main (){
	bordenados = 0;
	setlocale (LC_ALL, "spanish");
	for (ciclo=0; ciclo == 0; ){
		menu ();
		switch (opcion){
			case (1):
				captura ();
				break;
			case (2):
				archivo ();
				break;	
			case (3):
				impresion (); 
				system ("pause");
				break;						
			case (4):
				t_ini = clock(); 
				busquedaSec ();
				t_fin = clock();					   
				cout<<"\n\n Tiempo de busqueda por el metodo secuencial :  ";
    			secs = (double)(t_fin - t_ini) / (double)CLOCKS_PER_SEC;    // determina los milisegundo utilizados
    			printf("%.16g milisegundos", secs * 1000.0);                // imprime el tiempo utilizado
    			cout<<"\n\n";            
				break;
			case (5):
				if (bordenados == 1){
					//cout<<"\nBusqueda Binaria\n";
					t_ini = clock();  
					//impresion(); 
					busquedaBin();
					t_fin = clock();					   
					cout<<"\n\n Tiempo de busqueda por el metodo secuencial :  ";
    				secs = (double)(t_fin - t_ini) / (double)CLOCKS_PER_SEC;    // determina los milisegundo utilizados
    				printf("%.16g milisegundos", secs * 1000.0);                // imprime el tiempo utilizado
    				cout<<"\n\n";     
					//system ("pause");	
			    }
			    else {
			    	cout<<"\nLos datos necesitan estar ordenados";
				}
				break;
			case (6):
				busquedaDuplicados ();
				break;	
			case (7):
				t_ini = clock();  
				burbujaMenMay ();
				t_fin = clock();					   
				cout<<"\n\n Tiempo de ordenamiento por el metodo de Burbuja de Menor a Mayor :  ";
    			secs = (double)(t_fin - t_ini) / (double)CLOCKS_PER_SEC;    // determina los milisegundo utilizados
    			printf("%.16g milisegundos", secs * 1000.0);                // imprime el tiempo utilizado
    			cout<<"\n\n";     
				break;
			case (8):
				t_ini = clock();  
				burbujaMayMen ();
				t_fin = clock();
				cout<<"\n\n Tiempo de ordenamiento por el metodo de Burbuja de Mayor a Menor:  ";
    			secs = (double)(t_fin - t_ini) / (double)CLOCKS_PER_SEC;    // determina los milisegundo utilizados
    			printf("%.16g milisegundos", secs * 1000.0);                // imprime el tiempo utilizado
    			cout<<"\n\n";   
				break;
			case (9):
				t_ini = clock();  
				ordenamientoQuick( );  
				t_fin = clock();
				cout<<"\n\n Tiempo de ordenamiento por el metodo de Burbuja de Mayor a Menor:  ";
    			secs = (double)(t_fin - t_ini) / (double)CLOCKS_PER_SEC;    // determina los milisegundo utilizados
    			printf("%.16g milisegundos", secs * 1000.0);                // imprime el tiempo utilizado
    			cout<<"\n\n";   
				break;					
			case (10):
				duplicarNum ();
				break;		
			case (11):
				t_ini = clock();  
				flotacion ();
				t_fin = clock();
				cout<<"\n\n Tiempo de ordenamiento por el metodo de Burbuja de Mayor a Menor:  ";
    			secs = (double)(t_fin - t_ini) / (double)CLOCKS_PER_SEC;    // determina los milisegundo utilizados
    			printf("%.16g milisegundos", secs * 1000.0);                // imprime el tiempo utilizado
    			cout<<"\n\n";   
				break;
			case (12):
				t_ini = clock();  
				seleccion ();
				t_fin = clock();
				cout<<"\n\n Tiempo de ordenamiento por el metodo de Burbuja de Mayor a Menor:  ";
    			secs = (double)(t_fin - t_ini) / (double)CLOCKS_PER_SEC;    // determina los milisegundo utilizados
    			printf("%.16g milisegundos", secs * 1000.0);                // imprime el tiempo utilizado
    			cout<<"\n\n";   
				break;	
			case (13):
				t_ini = clock();  
				insercion ();
				t_fin = clock();
				cout<<"\n\n Tiempo de ordenamiento por el metodo de Burbuja de Mayor a Menor:  ";
    			secs = (double)(t_fin - t_ini) / (double)CLOCKS_PER_SEC;    // determina los milisegundo utilizados
    			printf("%.16g milisegundos", secs * 1000.0);                // imprime el tiempo utilizado
    			cout<<"\n\n";   
				break;	
			case (14):
				t_ini = clock();  
				ordenamiento ();
				t_fin = clock();
				cout<<"\n\n Tiempo de ordenamiento por el metodo de Burbuja de Mayor a Menor:  ";
    			secs = (double)(t_fin - t_ini) / (double)CLOCKS_PER_SEC;    // determina los milisegundo utilizados
    			printf("%.16g milisegundos", secs * 1000.0);                // imprime el tiempo utilizado
    			cout<<"\n\n";   
				break;
			case (15):
				if(bdatos!=1){
					cout<<"No puedes entrar a la funcion ya que no se ha leido ningun archivo\n";
					break;
				}else{
					if(!validarNegativo()){
						if(!validarRango()){
							calculoIntCompuesto();
							break;
						}else{
							cout<<"Numeros fuera de rango valido (1000-250000)\n";
							break;	
						}
					}else{
						cout<<"No puedes trabajar con numeros negativos\n";
						break;
					}
				}
 			case (16):
 				if(bdatos!=1){
					cout<<"No puedes entrar a la funcion ya que no se ha leido ningun archivo\n";
					break;
				}else{
					if(!validarNegativo()){
						if(!validarRango()){
							calculoIntSimple ();
							break;
						}else{
							cout<<"Numeros fuera de rango valido (1000-250000)\n";
							break;	
						}
					}else{
						cout<<"No puedes trabajar con numeros negativos\n";
						break;
					}
				}
  			case (17):
  				if(bdatos!=1){
					cout<<"No puedes entrar a la funcion ya que no se ha leido ningun archivo\n";
					break;
				}else{
					if(!validarNegativo()){
						if(!validarRango()){
							calculoCuotaMensual ();
							break;
						}else{
							cout<<"Numeros fuera de rango valido (1000-250000)\n";
							break;	
						}
					}else{
						cout<<"No puedes trabajar con numeros negativos\n";
						break;
					}
				}															
			case (18):
				guardarArchivo ();
				break;					
			case (19):
    			if (flag_guardar != 1) {
        			cout << "\nNo puede salir sin guardar el archivo. Use otra opci�n.";
       				system("pause");
        			break;
    			} else {
        			ciclo = 1;
        			cout << "\nGracias por trabajar con el programa\n";
    			}
    			break;
	
			default:
				cout<<"\nSelección de opción incorrecta";				
		}
	system ("pause");		
	}		
	cout<<endl;
	system ("pause");
}


int menu (){
	system ("cls");
	cout<<"\n\tMenu";
	cout<<"\n1 Captura de datos";
	cout<<"\n2 Lectura de archivo";
	cout<<"\n3 Impresion de datos";	
	cout<<"\n4 Busqueda secuencial";
	cout<<"\n5 Busqueda binaria";
	cout<<"\n6 Busqueda de duplicados";
	cout<<"\n7 Ordenamiento Burbuja Menor Mayor";
	cout<<"\n8 Ordenamiento Burbuja Mayor Menor";
	cout<<"\n9 Ordenamiento QuickSort";
	cout<<"\n10 Duplicar un numero";	
	cout<<"\n11 Ordenamiento metodo flotacion";
	cout<<"\n12 Ordenamiento metodo seleccion";	
	cout<<"\n13 Ordenamiento metodo insercion";	
	cout<<"\n14 Ordenamiento metodo heapsort";	
	cout<< "\n15 - Calculo prestamo con interes variable ";
    cout<< "\n16 - Calculo prestamo con interes fijo";
    cout<< "\n17 - Calculo prestamo con pagos mensuales";
	cout<<"\n18 Guardar archivo";	
	cout<<"\n19 Salir";
	cout<<"\nTeclee el numero de la opción deseada:  ";
	cin>>opcion;
	return (0);
}

