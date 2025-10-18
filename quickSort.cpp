#include <stdlib.h>
#include <stdio.h>
int troca=0, comparacao = 0;

//o *v pode ser substituido por v[10](mas precisa especificar o tamanho)
//o 'inicio' na primeira vez em que é particionado, é zero, mas após isso, pode não ser (na primeira execução é 0, e na segunda pode ser inicio = 2 por exemplo)
//o 'fim', é o último índice do vetor, mas não significa que vai ser o seu tamanho máximo (na primeira é o tamanho do vetor, mas na segunda pode ser menor)

int particiona(int *v, int inicio, int fim){ //no pivo, numeros quebrados/com virgula, sempre arrendoda pra baixa (2,5 = 2)
	int pivo=(v[inicio] + v[fim] + v[(inicio+fim)/2]) /3;//O melhor pivo é uma media dos valores(primeiro, ultimo e do meio)
	while (inicio < fim){ //condição para rodar a lista, indo da esquerda para a direita
		while (inicio<fim && v[inicio] <= pivo){ //condição:enquanto o índice de 'inicio' for menor do que o 'fim' e enquanto o valor daquela posição
			inicio += 1;						//for menor do que o pivo (ou seja, está rodando até achar um valor maior ou percorrer a lista inteira)
			comparacao += 1;	//a cada vez que roda, o 'inicio' percorre a lista e vai comparando a cada interação
		}						//quebrado o while, seja por percorrer a lista inteira ou achar um valor maior, continua
		if (inicio < fim){ //caso o while acima quebre por conta da segunda condição (dos valores), quer dizer que foi comparado, só que o codigo não foi rodado
			comparacao += 1;//e por isso não foi contabilizada a comparação, esse if serve para isso, corrigir essa comparação que teria desaparecido
		}//após passar por esse if:
		while (inicio < fim && v[fim] > pivo){ //essa condição serve para rodar a lista da direita para a esquerda, até encontrar um valor maior do que o pivo ou chegar
			fim -= 1;						//ao índice 'inicio', a cada interação, ocorre uma comparação e diminui o índice 'fim' 
			comparacao += 1;
		}
		if (inicio < fim){ //a mesma coisa do primeiro if para esse
			comparacao += 1;
		}//após tudo isso, caso tenha encontrado um valor maior e menor, ocorre a troca entre os dois, caso não tenha, troca com ele mesmo
		int aux = v[inicio];
		v[inicio] = v[fim];
		v[fim] = aux;
		troca += 1; //após ser executada essa parte, aumenta uma troca
	}
	return inicio; //quando o loop acaba, ou seja, a lista toda foi percorrida e os índices são iguais/estão no mesmo lugar e número
	//significa que à direita todos são maiores e à esquerda, menores. Retorna o 'inicio' para saber aonde começa e termina os subvetores consequentes
}

void quickSort(int *v, int inicio, int fim){
	if (inicio < fim){ //esse if serve para verificar a função base do quickSort, se ainda é possível andar a lista da esquerda para a direita
		//na primeira vez que chama o 'particiona', roda todo aquele codigo, ordenhando o vetor para a esquerda ser menor do que o pivo, e a direita, maior
		//após isso, o 'início é retornado, ou seja, o 'pos' tem o valor que era do 'inicio'
		int pos = particiona(v, inicio, fim); //com este valor retornado, é possível afirmar que o elemento dessa posição da lista está posicionado corretamente
		quickSort(v, inicio, pos-1);//então, fazendo a chamada recursiva, o próximo subvetor irá percorrer o vetor que foi levemente ordenado, indo do 'inicio' até a posição anterior a 'pos' (que está certa)
		quickSort(v, pos, fim); //enquanto a parte de cima roda da esquerda até a posição que está corretamente posicionada, essa vai da direita até a 'pos'
	}
}

void imprimir(int *v, int tam){
	int i;
	for (i=0;i<tam;i++){
		printf("| %d | ", v[i]);
	}
	printf("\n");
}

int main(){
	int tamanho=4;
	int vet[tamanho] = {3, 1, 4, 2};
	imprimir(vet, tamanho);
	quickSort(vet, 0, tamanho-1); //chama o método, passando o vetor, o índice 'inicio'=0 e o 'fim' como o tamanho
	printf("\n");
	imprimir(vet, tamanho); //após quebrar o método quickSort, significa que tudo está corretamente ordenado, printando a sequência correta
	printf("\nComparações: %i\nTrocas: %i", comparacao, troca);
	return 0;
	
}
