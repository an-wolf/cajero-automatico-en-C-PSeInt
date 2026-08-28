#include <stdio.h>
#include <string.h>

#define MAX_MOV 100

// Función para consultar saldo
void consultar(float saldo) {
    printf("Su saldo es: %.2f\n", saldo);
}

// Función para agregar movimientos
void agregar_movimientos(int tipo, float monto, float saldo_anterior, float saldo_nuevo, int *ult_mov, float movimientos[MAX_MOV][4]) {
    (*ult_mov)++;
    movimientos[*ult_mov][0] = tipo;           // Si el tipo es 1 = Retiro, 2 = Depósito (Funcion consultar_movimientos)
    movimientos[*ult_mov][1] = monto;          // Cantidad retirada o depositada
    movimientos[*ult_mov][2] = saldo_anterior; 
    movimientos[*ult_mov][3] = saldo_nuevo;    
}

// Función para retirar dinero
float retiro(float saldo, int *ult_mov, float movimientos[MAX_MOV][4]) {
    float retirar, nuevo_saldo = saldo;
    printf("¿Cuánto dinero desea retirar? ");
    scanf("%f", &retirar);

    if (retirar > 0) {
        if (retirar <= saldo) {
            nuevo_saldo = saldo - retirar;
            printf("Retiro exitoso\n");
            printf("Su nuevo saldo es: %.2f\n", nuevo_saldo);
            agregar_movimientos(1, retirar, saldo, nuevo_saldo, ult_mov, movimientos);
        } else {
            printf("Fondos insuficientes\n");
        }
    } else {
        printf("Cantidad inválida\n");
    }
    return nuevo_saldo;
}

// Función para depositar dinero
float depositar(float saldo, int *ult_mov, float movimientos[MAX_MOV][4]) {
    float deposito, nuevo_saldo = saldo;
    printf("¿Cuánto dinero desea depositar? ");
    scanf("%f", &deposito);

    if (deposito > 0) {
        nuevo_saldo = saldo + deposito;
        printf("Proceso realizado con éxito\n");
        printf("Su nuevo saldo es de: %.2f\n", nuevo_saldo);
        agregar_movimientos(2, deposito, saldo, nuevo_saldo, ult_mov, movimientos);
    } else {
        printf("Cantidad inválida\n");
    }
    return nuevo_saldo;
}

// Función para consultar movimientos
void consultar_movimientos(int ult_mov, float movimientos[MAX_MOV][4]) {
    printf("Historial de movimientos:\n");
    for (int registro = 1; registro <= ult_mov; registro++) {
        char tipo[10];
        if ((int)movimientos[registro][0] == 1) {
            strcpy(tipo, "Retiro");
        } else {
            strcpy(tipo, "Depósito");
        }
        float valor = movimientos[registro][1];
        float anterior = movimientos[registro][2];
        float nuevo = movimientos[registro][3];

        printf("%d - %s de (%.2f) antes tenía (%.2f) ahora tiene (%.2f)\n",
               registro, tipo, valor, anterior, nuevo);
    }
}

// Programa principal
int main() {
    int opcion, clave, ult_mov = 0;
    float saldoi = 0;
    char usuario[30], usuarioc[30] = "super_admin";
    char nom_usuario[30] = "Leo";
    int contra = 8016;
    float movimientos[MAX_MOV][4];

    printf("Bienvenido\n");
    printf("Por favor ingrese su usuario: ");
    scanf("%s", usuario);
    printf("Ingrese su contraseña: ");
    scanf("%d", &clave);

    if (strcmp(usuario, usuarioc) == 0 && clave == contra) {
        saldoi = 280000;

        do {
            printf("\n¡Bienvenido %s! ¿Qué desea realizar?\n", nom_usuario);
            printf("1. Consultar saldo\n");
            printf("2. Retirar dinero\n");
            printf("3. Depositar dinero\n");
            printf("4. Consultar movimientos\n");
            printf("6. Salir\n");
            printf("Opción: ");
            scanf("%d", &opcion);

            switch (opcion) {
                case 1:
                    consultar(saldoi);
                    break;
                case 2:
                    saldoi = retiro(saldoi, &ult_mov, movimientos);
                    break;
                case 3:
                    saldoi = depositar(saldoi, &ult_mov, movimientos);
                    break;
                case 4:
                    consultar_movimientos(ult_mov, movimientos);
                    break;
                case 6:
                    printf("Gracias, %s ¡vuelva pronto!\n", nom_usuario);
                    break;
                default:
                    printf("Opción inválida\n");
            }
        } while (opcion != 6);

    } else {
        printf("Usuario o contraseña incorrectos. Acceso denegado.\n");
    }

    return 0;
}
