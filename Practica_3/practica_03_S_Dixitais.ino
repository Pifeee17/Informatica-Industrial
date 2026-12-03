/*

	Autor: Diego Piferrer Sampedro
    
    Data: 03/12/2026
    
    Descripción da Práctica: Encender diferentes luces LED, através
    de duas variables, unha para o tempo, e outra para a cor do LED, 
    recibindo esta, pola terminal.
*/
/*
-------------------------------------------------
DEFININDO A COR DESDE A TERMINAL
-------------------------------------------------
*/
//DECLARANDO CONSTANTES
#define VERMELLA 12
#define VERDE 11
#define AMARELA 10
#define LARANXA 9
#define AZUL 8
#define BRANCA 7

String cor; // Definimos a variable

void setup()
{
  pinMode(BRANCA ,OUTPUT);// Pins que imos utilizar
  pinMode(AZUL ,OUTPUT);
  pinMode(LARANXA ,OUTPUT);
  pinMode(AMARELA ,OUTPUT);
  pinMode(VERDE,OUTPUT);
  pinMode(VERMELLA,OUTPUT);
  
  Serial.begin(9600); //Porto de comunicación con Arduino
  
  Serial.println("Que cor queres encender? (vermella, verde, amarela, laranxa, azul ou branca)");
  

}

void loop(){

    if(Serial.available() > 0){
   //Espera a que escriba el usuario
         
  	cor = Serial.readString(); //Recolle o valor introducido na terminal
	cor.trim();
      
    }


  if(cor == "vermella"){
    
	parpadear(VERMELLA, 500);
    
  }else if(cor == "verde"){
    
	parpadear(VERDE, 500);
    
  }else if(cor == "amarela"){
    
	parpadear(AMARELA, 500);
    
  }else if(cor == "laranxa"){

    parpadear(LARANXA, 500);
    
  }else if(cor == "azul"){
    
    parpadear(AZUL, 500);

    
  }else if(cor == "branca"){
    
	parpadear(BRANCA, 500);
    
  }
}

/*void parpadearVermella(){
  digitalWrite(VERMELLA, HIGH); //Encendemos o LED
  delay(500); // Wait for 500 millisecond(s)
  digitalWrite(VERMELLA, LOW); //Apagamos o LED
  delay(500); // Wait for 500 millisecond(s)
}

void parpadearVerde() {
  digitalWrite(VERDE, HIGH);
  delay(500); // Wait for 500 millisecond(s)
  digitalWrite(VERDE, LOW);
  delay(500); // Wait for 500 millisecond(s)
}

void parpadearAmarela() {
  digitalWrite(AMARELA, HIGH);
  delay(500); // Wait for 500 millisecond(s)
  digitalWrite(AMARELA, LOW);
  delay(500); // Wait for 500 millisecond(s)
}

void parpadearLaranxa(){
  digitalWrite(LARANXA, HIGH);
  delay(500); // Wait for 500 millisecond(s)
  digitalWrite(LARANXA, LOW);
  delay(500); // Wait for 500 millisecond(s)
}

void parpadearAzul(){
  digitalWrite(AZUL, HIGH);
  delay(500); // Wait for 500 millisecond(s)
  digitalWrite(AZUL, LOW);
  delay(500); // Wait for 500 millisecond(s)
}

void parpadearBranca(){
  digitalWrite(BRANCA, HIGH);
  delay(500); // Wait for 500 millisecond(s)
  digitalWrite(BRANCA, LOW);
  delay(500); // Wait for 500 millisecond(s)
}
*/
void parpadear(int pin, int tempo){
  
  String encendido = "LED " + cor + " encendido;";
  String apagado = " LED " + cor + " apagado.";
  
  digitalWrite(pin, HIGH);
  Serial.print(encendido);
  delay(tempo); // Wait for 500 millisecond(s)
  digitalWrite(pin, LOW);
  Serial.println(apagado);
  delay(tempo); // Wait for 500 millisecond(s)
}