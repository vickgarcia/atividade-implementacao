#include <stdio.h>
#include <time.h>

// função basica para mostrar o array
void printArray(int v[], int n)
{
    int i;
    for(i = 0; i < n; i++)
    {
        printf("%d ", v[i]);
    }
    printf("\n");
}

// BubbleSort
void bubbleSort(int v[], int n)
{
    int i, j, aux;

    for(i = 0; i < n-1; i++)
    {
        for(j = 0; j < n-1; j++)
        {
            if(v[j] > v[j+1])
            {
                aux = v[j];
                v[j] = v[j+1];
                v[j+1] = aux;
            }
        }
    }
}

// SelectionSort
void selectionSort(int v[], int n)
{
    int i, j, menor, aux;

    for(i = 0; i < n-1; i++)
    {
        menor = i;

        for(j = i+1; j < n; j++)
        {
            if(v[j] < v[menor])
            {
                menor = j;
            }
        }

        aux = v[i];
        v[i] = v[menor];
        v[menor] = aux;
    }
}

// InsertionSort
void insertionSort(int v[], int n)
{
    int i, j, chave;

    for(i = 1; i < n; i++)
    {
        chave = v[i];
        j = i-1;

        while(j >= 0 && v[j] > chave)
        {
            v[j+1] = v[j];
            j--;
        }

        v[j+1] = chave;
    }
}

// ShellSort
void shellSort(int v[], int n)
{
    int gap, i, j, aux;

    for(gap = n/2; gap > 0; gap = gap/2)
    {
        for(i = gap; i < n; i++)
        {
            aux = v[i];
            j = i;

            while(j >= gap && v[j-gap] > aux)
            {
                v[j] = v[j-gap];
                j = j-gap;
            }

            v[j] = aux;
        }
    }
}

// QuickSort
void quickSort(int v[], int inicio, int fim)
{
    int i = inicio;
    int j = fim;
    int pivo = v[inicio];
    int aux;

    while(i < j)
    {
        while(v[i] <= pivo && i < fim)
            i++;

        while(v[j] > pivo)
            j--;

        if(i < j)
        {
            aux = v[i];
            v[i] = v[j];
            v[j] = aux;
        }
    }

    v[inicio] = v[j];
    v[j] = pivo;

    if(inicio < j-1)
        quickSort(v, inicio, j-1);

    if(j+1 < fim)
        quickSort(v, j+1, fim);
}

// Merge
void merge(int v[], int inicio, int meio, int fim)
{
    int temp[10];
    int i = inicio;
    int j = meio+1;
    int k = inicio;

    while(i <= meio && j <= fim)
    {
        if(v[i] < v[j])
        {
            temp[k] = v[i];
            i++;
        }
        else
        {
            temp[k] = v[j];
            j++;
        }
        k++;
    }

    while(i <= meio)
    {
        temp[k] = v[i];
        i++;
        k++;
    }

    while(j <= fim)
    {
        temp[k] = v[j];
        j++;
        k++;
    }

    for(i = inicio; i <= fim; i++)
    {
        v[i] = temp[i];
    }
}

// MergeSort
void mergeSort(int v[], int inicio, int fim)
{
    int meio;

    if(inicio < fim)
    {
        meio = (inicio + fim) / 2;

        mergeSort(v, inicio, meio);
        mergeSort(v, meio+1, fim);

        merge(v, inicio, meio, fim);
    }
}

// programa principal que contem dados para saida.
int main()
{
    int v[10] = {8, 3, 5, 1, 9, 6, 2, 7, 4, 0};
    int n = 10;
    int op;

    clock_t inicio, fim;
    double tempo;

    printf("Array original:\n");
    printArray(v, n);

    printf("\nEscolha o algoritmo:\n");
    printf("1 - Bubble\n");
    printf("2 - Selection\n");
    printf("3 - Insertion\n");
    printf("4 - Quick\n");
    printf("5 - Merge\n");
    printf("6 - Shell\n");

    scanf("%d", &op);

    inicio = clock();

    if(op == 1)
        bubbleSort(v, n);

    if(op == 2)
        selectionSort(v, n);

    if(op == 3)
        insertionSort(v, n);

    if(op == 4)
        quickSort(v, 0, n-1);

    if(op == 5)
        mergeSort(v, 0, n-1);

    if(op == 6)
        shellSort(v, n);

    fim = clock();

    tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

    printf("\nArray ordenado:\n");
    printArray(v, n);

    printf("\nTempo: %f segundos\n", tempo);

    return 0;
}
