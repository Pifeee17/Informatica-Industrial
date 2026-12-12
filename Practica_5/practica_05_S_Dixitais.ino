/*
 * Proyecto: Práctica 05 - Saídas dixitais (V)
 * Descripción: Control de iluminación (pines 12 a 7) y extractor (pin 6)
 *   mediante órdenes por el monitor serie: ON, ECO01, ECO02 y OFF/otras.
 * Funcionamiento: Usa #define para escalar el número de relés de iluminación,
 *   bucles while con && para recorridos descendentes, el operador % para pares/impares
 *   y funciones auxiliares parametrizadas.
 * Autor: Diego Piferrer Sampedro 
 * Fecha: 12/12/2026
 */

#define PIN_INICIO_LUCES 12
#define NUM_RELES_LUCES 6
#define PIN_FIN_LUCES (PIN_INICIO_LUCES - NUM_RELES_LUCES + 1) // 7
#define PIN_EXTRACTOR (PIN_FIN_LUCES - 1)                      // 6

// Cambia a LOW / HIGH si tus relés activan por nivel bajo
#define RELE_ON HIGH
#define RELE_OFF LOW

unsigned long tiempoPaso = 400; // Tiempo en ms entre cada paso

// Función auxiliar para activar o desactivar un relé
void escribirRele(int pin, bool activar) {
  digitalWrite(pin, activar ? RELE_ON : RELE_OFF);
}

// Función auxiliar para controlar el relé del extractor
void controlarExtractor(bool activar) {
  escribirRele(PIN_EXTRACTOR, activar);
}

// Función auxiliar para recorrer los relés de iluminación en orden descendente
// modo: 1 = ON progresivo, 2 = ECO01 (impares ON, pares OFF),
//       3 = ECO02 (pares ON, impares OFF), 0 = OFF progresivo
void recorrerLucesDescendente(int modo, unsigned long retardo) {
  int pin = PIN_INICIO_LUCES;

  while (pin >= PIN_FIN_LUCES && pin > PIN_EXTRACTOR) {
    if (modo == 1) {
      escribirRele(pin, true);
      if (retardo > 0) delay(retardo);
    } else if (modo == 2) {
      escribirRele(pin, (pin % 2 != 0));
    } else if (modo == 3) {
      escribirRele(pin, (pin % 2 == 0));
    } else {
      escribirRele(pin, false);
      if (retardo > 0) delay(retardo);
    }
    pin--;
  }
}

void setup() {
  Serial.begin(9600);

  // Configurar pines de iluminación como salida mediante bucle while
  int pin = PIN_INICIO_LUCES;
  while (pin >= PIN_FIN_LUCES && pin > PIN_EXTRACTOR) {
    pinMode(pin, OUTPUT);
    escribirRele(pin, false);
    pin--;
  }

  // Configurar pin del extractor como salida y dejarlo apagado
  pinMode(PIN_EXTRACTOR, OUTPUT);
  controlarExtractor(false);

  Serial.println("Sistema listo. Escribe ON, ECO01, ECO02 o OFF:");
}

void loop() {
  if (Serial.available() > 0) {
    String orden = Serial.readStringUntil('\n');
    orden.trim();

    if (orden.length() == 0) {
      return;
    }

    Serial.print("Orden recibida: ");
    Serial.println(orden);

    if (orden == "ON") {
      recorrerLucesDescendente(1, tiempoPaso);
      controlarExtractor(true);
      Serial.println("Modo ON activado.");
    } else if (orden == "ECO01") {
      recorrerLucesDescendente(2, 0);
      controlarExtractor(true);
      Serial.println("Modo ECO01 activado (impares ON, pares OFF).");
    } else if (orden == "ECO02") {
      recorrerLucesDescendente(3, 0);
      controlarExtractor(true);
      Serial.println("Modo ECO02 activado (pares ON, impares OFF).");
    } else {
      recorrerLucesDescendente(0, tiempoPaso);
      controlarExtractor(false);
      Serial.println("Sistema apagado.");
    }
  }
}