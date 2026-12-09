
/*
  Autor: Diego Piferrer Sampedro
  Data: 09/12/2026

  Descripcion:
  Programa para controlar seis LEDs conectados aos pins
  dixitais do 12 ao 7 de Arduino.

  Mediante o monitor serie recibense as ordes ON e OFF.
  Coa orde ON acendense primeiro os LEDs pares en orde
  descendente, despois os impares en orde ascendente e
  finalmente apaganse todos en orde descendente.

  A secuencia repetese mentres a orde sexa ON.
*/

// DEFINICION DAS CONSTANTES
#define PRIMER_PIN 12
#define NUM_LEDS 6

int tempo = 500;
String orden = "";

// CONFIGURACION INICIAL
void setup() {

  // Configuramos os pins como saídas
  for(int i = PRIMER_PIN; i >= PRIMER_PIN - NUM_LEDS + 1; i--){
    pinMode(i, OUTPUT);
  }

  Serial.begin(9600);

  Serial.println("Introduce ON ou OFF:");
}

// BUCLE PRINCIPAL
void loop() {

  lerOrden();

  if(orden == "ON") {

    encenderPares();
    encenderImpares();
    apagarTodos();

  } else if(orden == "OFF") {

    apagarTodos();
    orden = "";

  }

}

// LER A ORDE INTRODUCIDA NA TERMINAL
void lerOrden() {

  if(Serial.available() > 0) {

    orden = Serial.readStringUntil('\n');
    orden.trim();
    orden.toUpperCase();

  }

}

// ACENDER OS LEDS PARES EN ORDE DESCENDENTE
void encenderPares() {

  int i = PRIMER_PIN;

  while(i >= PRIMER_PIN - NUM_LEDS + 1 && orden == "ON") {

    if(i % 2 == 0) {

      digitalWrite(i, HIGH);
      delay(tempo);

    }

    lerOrden();
    i--;

  }

}

// ACENDER OS LEDS IMPARES EN ORDE ASCENDENTE
void encenderImpares() {

  int j = PRIMER_PIN - NUM_LEDS + 1;

  while(j <= PRIMER_PIN && orden == "ON") {

    if(j % 2 != 0) {

      digitalWrite(j, HIGH);
      delay(tempo);

    }

    lerOrden();
    j++;

  }

}

// APAGAR TODOS OS LEDS EN ORDE DESCENDENTE
void apagarTodos() {

  int l = PRIMER_PIN;

  while(l >= PRIMER_PIN - NUM_LEDS + 1) {

    digitalWrite(l, LOW);
    delay(tempo);

    lerOrden();
    l--;

  }

}
