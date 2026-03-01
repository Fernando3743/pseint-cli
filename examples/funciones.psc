SubProceso result <- Factorial(n)
	Definir result Como Entero
	Si n <= 1 Entonces
		result <- 1
	SiNo
		result <- n * Factorial(n - 1)
	FinSi
FinSubProceso

Proceso Funciones
	Definir i Como Entero
	Para i <- 1 Hasta 10 Hacer
		Escribir "Factorial(", i, ") = ", Factorial(i)
	FinPara
FinProceso
