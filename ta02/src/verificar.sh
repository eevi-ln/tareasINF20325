contador=0
for caso in A B C D E F
do
	coincidencia=0
	cmp -s ../testCases/suite${caso}/salida_${caso}_esperada.txt ../testCases/suite${caso}/salida${caso}Real.txt
	if [[ $? -eq 0 ]]
	then
		coincidencia=$((++coincidencia))
		echo "CASO ${caso} stdout : SI"
	else
		echo "CASO ${caso} stdout : NO"
	fi

	cmp -s ../testCases/suite${caso}/arbol_${caso}_esperado.txt arbol_${caso}.txt
	if [[ $? -eq 0 ]]
	then
		coincidencia=$((++coincidencia))
		echo "CASO ${caso} arbol : SI"
	else
		echo "CASO ${caso} arbol : NO"
	fi

	if [[ coincidencia -eq 2 ]]
	then
		contador=$((++contador))
	fi
	echo "----------------"
done
echo "Suites aprobados : ${contador}/6"

contadorAVL=0
for caso in LL LR RL RR
do
	coincidencia=0
	cmp -s ../testCases/suite${caso}/salida_AVL_${caso}_esperada.txt ../testCases/suite${caso}/salidaAVL_${caso}Real.txt
	if [[ $? -eq 0 ]]
	then
		coincidencia=$((++coincidencia))
		echo "CASO AVL${caso} stdout : SI"
	else
		echo "CASO AVL${caso} stdout : NO"
	fi

	cmp -s ../testCases/suite${caso}/arbol_AVL_${caso}_esperado.txt arbol_AVL_${caso}.txt
	if [[ $? -eq 0 ]]
	then
		coincidencia=$((++coincidencia))
		echo "CASO AVL${caso} arbol : SI"
	else
		echo "CASO AVL${caso} arbol : NO"
	fi

	if [[ coincidencia -eq 2 ]]
	then
		contadorAVL=$((++contadorAVL))
	fi
	echo "----------------"
done
echo "AVLs aprobados : ${contadorAVL}/4"
echo "====  TOTAL : $((contadorAVL + contador))/10 ===="
