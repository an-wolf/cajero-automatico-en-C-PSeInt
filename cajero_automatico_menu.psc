Funcion consultar (saldo)    
    Escribir "Su saldo es: ", saldo
FinFuncion

Funcion nuevo_saldo <- retiro (saldo, ult_mov Por Referencia, movimientos) 
    Definir retirar, nuevo_saldo Como Real
	nuevo_saldo <- saldo
	
    Escribir "¿Cuánto dinero desea retirar? "
	Leer retirar
	
	Si retirar > 0
		Si retirar <= saldo  Entonces
			ult_mov <- ult_mov + 1
			nuevo_saldo <- saldo - retirar
			
			Escribir "Retiro exitoso"
			Escribir "Su nuevo saldo es: ", nuevo_saldo
			Escribir "Ultimo movimiento es: " ult_mov
			
			movimientos[ult_mov, 1] <- 1
			movimientos[ult_mov, 2] <- retirar
			movimientos[ult_mov, 3] <- saldo
			movimientos[ult_mov, 4] <- nuevo_saldo
		SiNo
			Escribir "Fondos insuficientes"
		FinSi
	SiNo
		Escribir 'Cantidad invalida'
	FinSi	
FinFuncion


Funcion nuevo_saldo <- depositar(monto)
    Definir deposito Como Real
    Escribir "¿Cuánto dinero desea depositar? "
	Leer deposito
	
	Si deposito > 0 Entonces
		nuevo_saldo <- monto + deposito
		Escribir 'Proceso realizado con exito'
		Escribir 'Su nuevo saldo es de: ', nuevo_saldo
	SiNo
        Escribir "Cantidad inválida"
    FinSi
FinFuncion

Funcion consultar_movimientos(ult_mov, movimientos)	
    Escribir "Historial de movimientos"
	
	Para registro <- 1 Hasta ult_mov
		tipo <- "Deposito"
		Si movimientos[registro, 1] = 1 Entonces
			tipo <- "Retiro"
		FinSi
		
		valor <- movimientos[registro, 2]
		anterior <- movimientos[registro, 3]
		nuevo <- movimientos[registro, 4]
		
		Escribir tipo " por un valor de (" valor ")"
	FinPara
	
	Escribir ""
FinFuncion

Algoritmo cajero_automatico_menu
    Definir opcion, clave, ult_mov Como Entero
	Definir saldoi Como Real
	Definir usuario, nom_usuario Como Caracter
	// Soporta hasta 100 movimientos donde (tipo, valor, saldo_ant, nuevo_sal)
	Dimensionar movimientos[100, 4]
	
	ult_mov <- 0
	usuarioc <- 'super_admin'
	nom_usuario <- 'Leo'
	contra <- 8016
	
	Escribir ("Bienvenido")
	Escribir "Por favor ingrese su usuario:"
    Leer usuario
    Escribir "Ingrese su contraseña:"
    Leer clave
	
	// Validar credenciales	
    Si usuario = usuarioc Y clave = contra Entonces
		saldoi <- 280000
	
    Repetir
        Escribir "¡Bienvenido! ", nom_usuario " ¿Que desea realizar? " 
        Escribir "1. Consultar saldo"
        Escribir "2. Retirar dinero"
        Escribir "3. Depositar dinero"
        Escribir "4. Consultar movimientos"
        Escribir "6. Salir"
        Leer opcion
        
        Si opcion = 1 Entonces
            consultar(saldoi)
        FinSi
        
        Si opcion = 2 Entonces
            saldoi <- retiro(saldoi, ult_mov, movimientos)
        FinSi
        
        Si opcion = 3 Entonces
            saldoi <- depositar(saldoi)
        FinSi
        
        Si opcion = 4 Entonces
            consultar_movimientos(ult_mov, movimientos)
        FinSi
        
    Hasta Que opcion = 6 
	Escribir 'Gracias, ', nom_usuario, ' ¡vuelva pronto!'
	SiNo
		Escribir "Usuario o contraseña incorrectos. Acceso denegado."
	FinSi
	
FinAlgoritmo
