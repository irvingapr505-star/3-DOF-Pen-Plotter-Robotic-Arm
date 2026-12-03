#include <Servo.h>
#include <avr/pgmspace.h>

// CUADRADO + TRIANGULO: trayectorias originales que funcionaron.
// Pines: base D3, primer brazo D5, segundo brazo D6, LED D13.
// Conversion confirmada: D3 = CAD, D5 = CAD, D6 = 120 - CAD.
// Reposo fisico: (0, 0, 120) grados.
// Una sola ejecucion: reposo -> cuadrado -> reposo -> pausa 3 s
// -> triangulo -> reposo. LED encendido hasta el final.

Servo servoBase, servoBrazo1, servoBrazo2;
const byte PIN_BASE = 30, PIN_BRAZO1 = 50, PIN_BRAZO2 = 60, PIN_LED = 13;
const int REPOSO_BASE = 0, REPOSO_BRAZO1 = 0, REPOSO_BRAZO2 = 120;
const uint16_t N_CUADRADO = 189;
const uint16_t N_TRIANGULO = 126;
const unsigned long ESPERA_INICIAL_MS = 2000UL;
const unsigned long ESPERA_ENTRE_FIGURAS_MS = 3000UL;
const unsigned long TIEMPO_CUADRADO_MS = 15000UL;
const unsigned long TIEMPO_TRIANGULO_MS = 10000UL;
const unsigned int PASO_MS = 20;
const float VELOCIDAD_PREPARACION = 25.0f; // grados/segundo

// Angulos ABSOLUTOS CAD en decimas de grado, almacenados en FLASH.

const int16_t angulosBaseCuadrado[189] PROGMEM = {
  703, 703, 704, 705, 706, 708, 710, 712, 714, 716, 718, 720, 723, 725,
  728, 730, 733, 736, 739, 741, 744, 747, 750, 754, 757, 760, 763, 767,
  770, 774, 778, 782, 786, 790, 794, 798, 802, 806, 811, 815, 820, 825,
  830, 834, 839, 844, 850, 855, 860, 866, 871, 877, 882, 888, 894, 900,
  906, 912, 918, 924, 930, 937, 943, 949, 956, 963, 969, 976, 983, 990,
  996, 1003, 1010, 1017, 1024, 1031, 1039, 1046, 1053, 1060, 1067, 1075, 1082, 1089,
  1096, 1103, 1101, 1097, 1092, 1087, 1083, 1080, 1079, 1078, 1076, 1073, 1071, 1068,
  1066, 1064, 1062, 1060, 1058, 1056, 1054, 1052, 1050, 1048, 1047, 1045, 1043, 1041,
  1040, 1038, 1036, 1035, 1033, 1032, 1030, 1028, 1027, 1025, 1024, 1023, 1021, 1020,
  1018, 1017, 1011, 1005, 999, 993, 986, 979, 973, 966, 959, 951, 944, 937,
  930, 922, 915, 908, 900, 893, 885, 877, 870, 862, 854, 847, 839, 831,
  823, 815, 807, 800, 792, 784, 777, 777, 778, 778, 776, 773, 771, 769,
  767, 765, 762, 760, 758, 755, 752, 749, 746, 743, 740, 737, 733, 729,
  725, 722, 718, 712, 705, 705, 719
};

const int16_t angulosBrazo1Cuadrado[189] PROGMEM = {
  597, 597, 597, 597, 597, 597, 597, 597, 597, 597, 597, 597, 597, 597,
  597, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596,
  596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596,
  596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596,
  596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596,
  596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 597, 597, 597,
  597, 597, 598, 599, 599, 600, 601, 602, 603, 604, 605, 607, 608, 610,
  612, 613, 615, 618, 620, 622, 624, 627, 630, 632, 635, 638, 641, 645,
  648, 652, 655, 659, 663, 667, 672, 676, 681, 685, 690, 696, 701, 706,
  712, 718, 718, 715, 712, 710, 709, 709, 709, 708, 707, 706, 706, 705,
  705, 705, 704, 704, 704, 704, 704, 705, 705, 705, 706, 706, 707, 708,
  709, 710, 711, 712, 713, 715, 714, 706, 699, 693, 686, 680, 674, 668,
  663, 657, 652, 647, 642, 637, 633, 629, 625, 621, 617, 614, 611, 608,
  605, 603, 601, 599, 598, 597, 597
};

const int16_t angulosBrazo2CADCuadrado[189] PROGMEM = {
  1166, 1167, 1169, 1170, 1171, 1172, 1172, 1173, 1174, 1174, 1175, 1175, 1175, 1176,
  1176, 1176, 1177, 1177, 1177, 1178, 1178, 1179, 1180, 1181, 1181, 1182, 1183, 1184,
  1185, 1186, 1186, 1187, 1187, 1188, 1189, 1189, 1190, 1190, 1191, 1191, 1192, 1193,
  1193, 1193, 1194, 1194, 1195, 1195, 1195, 1196, 1196, 1196, 1196, 1196, 1196, 1196,
  1196, 1196, 1196, 1196, 1196, 1196, 1195, 1195, 1194, 1194, 1193, 1193, 1192, 1191,
  1190, 1189, 1188, 1187, 1186, 1184, 1183, 1182, 1180, 1178, 1177, 1175, 1173, 1171,
  1168, 1165, 1159, 1154, 1148, 1143, 1137, 1130, 1122, 1115, 1107, 1100, 1092, 1084,
  1076, 1068, 1060, 1051, 1043, 1034, 1025, 1016, 1007, 997, 988, 978, 968, 958,
  947, 937, 926, 915, 903, 892, 880, 868, 856, 843, 831, 818, 804, 791,
  777, 762, 762, 770, 777, 783, 784, 784, 785, 788, 790, 791, 793, 794,
  794, 795, 796, 796, 796, 796, 796, 795, 794, 793, 792, 791, 789, 787,
  785, 783, 780, 777, 774, 770, 773, 790, 808, 825, 841, 857, 873, 889,
  905, 921, 936, 951, 966, 981, 996, 1010, 1025, 1039, 1053, 1066, 1080, 1094,
  1107, 1120, 1133, 1145, 1157, 1170, 1175
};

const int16_t angulosBaseTriangulo[126] PROGMEM = {
  723, 722, 722, 722, 722, 723, 723, 724, 726, 727, 729, 731, 733, 735,
  737, 739, 741, 744, 746, 748, 751, 753, 756, 758, 761, 764, 766, 769,
  772, 775, 778, 780, 783, 786, 789, 792, 795, 798, 802, 805, 808, 811,
  814, 817, 820, 824, 827, 830, 833, 837, 840, 843, 846, 849, 853, 856,
  859, 862, 865, 869, 872, 875, 878, 881, 884, 887, 891, 896, 902, 908,
  912, 915, 919, 922, 926, 929, 933, 937, 942, 946, 950, 955, 960, 964,
  970, 975, 980, 986, 992, 998, 1004, 1010, 1017, 1024, 1031, 1039, 1047, 1055,
  1063, 1072, 1078, 1077, 1068, 1055, 1042, 1029, 1016, 1002, 988, 974, 960, 945,
  930, 916, 901, 885, 870, 855, 840, 824, 809, 793, 778, 763, 748, 733
};

const int16_t angulosBrazo1Triangulo[126] PROGMEM = {
  597, 597, 598, 598, 598, 598, 598, 599, 599, 599, 599, 599, 599, 600,
  600, 600, 600, 601, 601, 601, 602, 602, 603, 603, 603, 604, 604, 605,
  606, 606, 607, 607, 608, 609, 610, 610, 611, 612, 613, 614, 615, 616,
  618, 619, 620, 621, 623, 624, 626, 627, 629, 631, 633, 635, 637, 639,
  641, 643, 645, 648, 650, 653, 656, 659, 662, 665, 668, 670, 670, 669,
  666, 662, 659, 656, 653, 650, 646, 643, 641, 638, 635, 632, 630, 627,
  625, 622, 620, 618, 616, 614, 612, 610, 608, 606, 605, 604, 602, 601,
  600, 599, 598, 597, 597, 596, 596, 596, 596, 596, 596, 596, 596, 596,
  596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 596, 597
};

const int16_t angulosBrazo2CADTriangulo[126] PROGMEM = {
  1165, 1164, 1162, 1161, 1159, 1157, 1155, 1154, 1152, 1150, 1148, 1147, 1145, 1143,
  1142, 1140, 1138, 1135, 1133, 1131, 1129, 1126, 1124, 1121, 1118, 1115, 1112, 1109,
  1106, 1103, 1100, 1096, 1093, 1089, 1086, 1082, 1078, 1074, 1069, 1065, 1061, 1056,
  1051, 1046, 1041, 1036, 1031, 1025, 1020, 1014, 1008, 1002, 996, 990, 983, 977,
  970, 963, 955, 948, 940, 933, 925, 916, 908, 899, 891, 886, 885, 888,
  896, 906, 915, 924, 934, 943, 952, 961, 970, 979, 988, 997, 1006, 1015,
  1024, 1033, 1042, 1051, 1059, 1068, 1076, 1085, 1093, 1101, 1109, 1117, 1125, 1133,
  1141, 1148, 1158, 1168, 1176, 1179, 1182, 1185, 1187, 1189, 1191, 1193, 1194, 1195,
  1196, 1196, 1196, 1196, 1196, 1195, 1194, 1192, 1191, 1189, 1186, 1183, 1180, 1176
};

int leerGrados(const int16_t *tabla, uint16_t indice) {
  long decimas = (int16_t)pgm_read_word(&tabla[indice]);
  return (int)((decimas + 5L) / 10L);
}

void escribir(int base, int brazo1, int brazo2) {
  servoBase.write(constrain(base, 0, 180));
  servoBrazo1.write(constrain(brazo1, 0, 180));
  servoBrazo2.write(constrain(brazo2, 0, 180));
}

// Exactamente el mismo movimiento suave de los codigos probados.
void irSuave(int desdeB, int desde1, int desde2,
             int hastaB, int hasta1, int hasta2) {
  int mayorCambio = max(abs(hastaB - desdeB),
                    max(abs(hasta1 - desde1), abs(hasta2 - desde2)));
  unsigned long duracion = (unsigned long)mayorCambio * 1000UL /
                           (unsigned long)VELOCIDAD_PREPARACION;
  if (duracion < PASO_MS) duracion = PASO_MS;
  unsigned long inicio = millis();
  while (true) {
    unsigned long transcurrido = millis() - inicio;
    if (transcurrido >= duracion) break;
    float proporcion = (float)transcurrido / (float)duracion;
    escribir(desdeB + (int)round((hastaB - desdeB) * proporcion),
            desde1 + (int)round((hasta1 - desde1) * proporcion),
            desde2 + (int)round((hasta2 - desde2) * proporcion));
    delay(PASO_MS);
  }
  //escribir(hastaB, hasta1, hasta2);
}

// Reproduce una trayectoria CAD completa y vuelve a la posicion de reposo.
void ejecutarFigura(const int16_t *base, const int16_t *brazo1,
                   const int16_t *brazo2CAD, uint16_t n,
                   unsigned long tiempoDibujoMs) {
  const int inicioBase = leerGrados(base, 0);
  const int inicioBrazo1 = leerGrados(brazo1, 0);
  const int inicioBrazo2 = 120 - leerGrados(brazo2CAD, 0);

  irSuave(REPOSO_BASE, REPOSO_BRAZO1, REPOSO_BRAZO2,
          inicioBase, inicioBrazo1, inicioBrazo2);
  delay(500); // Misma pausa antes de trazar.

  unsigned long inicioDibujo = millis();
  for (uint16_t i = 0; i < n; i++) {
    unsigned long instante = (unsigned long)i * tiempoDibujoMs / (n - 1);
    while (millis() - inicioDibujo < instante) { /* sincronizacion */ }
    int b  = leerGrados(base, i);
    int j1 = leerGrados(brazo1, i);
    int j2 = 120 - leerGrados(brazo2CAD, i);
    escribir(b, j1, j2);
  }
  delay(500); // Mismo asentamiento tras la figura.

  irSuave(leerGrados(base, n - 1),
          leerGrados(brazo1, n - 1),
          120 - leerGrados(brazo2CAD, n - 1),
          REPOSO_BASE, REPOSO_BRAZO1, REPOSO_BRAZO2);
}

void setup() {
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, HIGH);
  servoBase.attach(PIN_BASE);
  servoBrazo1.attach(PIN_BRAZO1);
  servoBrazo2.attach(PIN_BRAZO2);

  // 1) Posicion inicial cero, esperar 2 segundos.
  escribir(REPOSO_BASE, REPOSO_BRAZO1, REPOSO_BRAZO2);
  delay(ESPERA_INICIAL_MS);

  // 2) Cuadrado y regreso suave a cero.
  //ejecutarFigura(angulosBaseCuadrado, angulosBrazo1Cuadrado,
                //angulosBrazo2CADCuadrado, N_CUADRADO, TIEMPO_CUADRADO_MS);

  // 3) Permanecer en cero durante 3 segundos.
  //delay(ESPERA_ENTRE_FIGURAS_MS);

  // 4) Triangulo y regreso suave a cero.
  //ejecutarFigura(angulosBaseTriangulo, angulosBrazo1Triangulo,
                //angulosBrazo2CADTriangulo, N_TRIANGULO, TIEMPO_TRIANGULO_MS);

  // 5) Apagar LED, fin de la secuencia.
  digitalWrite(PIN_LED, LOW);
}

void loop() {
  // No repetir.
}
