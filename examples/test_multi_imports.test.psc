Importar "sumar.psc" Como Sumar
Importar "restar.psc" Como Restar

PruebasDe "Aritmetica"
	Probar "suma con expresiones"
		VerificarSalida Sumar(1+2, 4*2) Contiene "11"
	FinProbar
	Probar "resta positivos"
		VerificarSalida Restar(9, 4) Contiene "5"
	FinProbar
	Probar "resta con expresion"
		VerificarSalida Restar(10, 1+2) Contiene "7"
	FinProbar
FinPruebasDe
