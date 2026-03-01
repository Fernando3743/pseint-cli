SubProceso result <- Factorial(n)
    Definir result, i Como Entero
    result <- 1
    Para i <- 1 Hasta n Hacer
        result <- result * i
    FinPara
FinSubProceso

PruebasDe "Factorial"
    Probar "Factorial de 1 es 1"
        Verificar Factorial(1) = 1
    FinProbar
    Probar "Factorial de 5 es 120"
        Verificar Factorial(5) = 120
    FinProbar
    Probar "Factorial de 10 es 3628800"
        Verificar Factorial(10) = 3628800
    FinProbar
FinPruebasDe
