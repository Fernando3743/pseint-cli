SubProceso result <- SumaNaturales(n)
    Definir result, i Como Entero
    result <- 0
    Para i <- 1 Hasta n Hacer
        result <- result + i
    FinPara
FinSubProceso

PruebasDe "Suma de numeros naturales"
    Probar "Suma de los primeros 5 numeros"
        Verificar SumaNaturales(5) = 15
    FinProbar
    Probar "Suma de 1"
        Verificar SumaNaturales(1) = 1
    FinProbar
    Probar "Suma de 10"
        Verificar SumaNaturales(10) = 55
    FinProbar
FinPruebasDe
