#include <iostream>
#include <cstdlib>
using namespace std;

#define MAX 30
#define SENTINELA -2147483647

struct No {
    int dado;
    struct No *ant;
};

struct PilhaLista {
    No *topo;
};

PilhaLista* initLista() {
    PilhaLista *p = new PilhaLista;
    p->topo = NULL;
    return p;
}

int isEmptyLista(PilhaLista *p) {
    return (p->topo == NULL);
}

int countLista(PilhaLista *p) {
    int i = 0;
    No *no = p->topo;
    while (no != NULL) {
        i++;
        no = no->ant;
    }
    return i;
}

void pushLista(PilhaLista *p, int v) {
    No *no = new No;
    no->dado = v;
    no->ant  = p->topo;
    p->topo  = no;
}

int popLista(PilhaLista *p) {
    int v = -1;
    int podeDesempilhar = (!isEmptyLista(p));
    if (podeDesempilhar) {
        No *no = p->topo;
        v = no->dado;
        p->topo = no->ant;
        free(no);
    }
    return v;
}

void freePilhaLista(PilhaLista *p) {
    No *no = p->topo;
    while (no != NULL) {
        No *temp = no->ant;
        free(no);
        no = temp;
    }
    free(p);
}

struct PilhaArray {
    int qtde;
    int elementos[MAX];
};

PilhaArray* initArray() {
    PilhaArray *p = new PilhaArray;
    p->qtde = 0;
    return p;
}

int isEmptyArray(PilhaArray *p) {
    return (p->qtde == 0);
}

int countArray(PilhaArray *p) {
    return p->qtde;
}

int pushArray(PilhaArray *p, int v) {
    int podeEmpilhar = (p->qtde < MAX);
    if (podeEmpilhar) {
        p->elementos[p->qtde++] = v;
    }
    return podeEmpilhar;
}

int popArray(PilhaArray *p) {
    int v = -1;
    int podeDesempilhar = (p->qtde > 0);
    if (podeDesempilhar) {
        v = p->elementos[--p->qtde];
    }
    return v;
}

void freePilhaArray(PilhaArray *p) {
    free(p);
}

void cabecalho(int anterior) {
    system("cls");
    cout << "--------------------------" << endl;
    cout << "-- Digite 30 numeros em ordem crescente" << endl;
    if (anterior != SENTINELA)
        cout << "-- Ultimo aceito: " << anterior << endl;
    cout << "--------------------------" << endl;
}

int main(int argc, char** argv) {
    PilhaLista *paresLista   = initLista();
    PilhaLista *imparesLista = initLista();
    PilhaArray *paresArray   = initArray();
    PilhaArray *imparesArray = initArray();

    int anterior = SENTINELA;
    int numero;

    cabecalho(anterior);

    for (int i = 1; i <= MAX; i++) {
        int valido = 0;
        while (!valido) {
            cout << "Numero [" << i << "/" << MAX << "]: ";
            if (!(cin >> numero)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cabecalho(anterior);
                cout << "[ERRO] Digite apenas numeros inteiros." << endl;
            } else if (numero <= anterior) {
                cabecalho(anterior);
                cout << "[ERRO] deve ser maior que o anterior (" << anterior << ")." << endl;
            } else {
                valido = 1;
            }
        }

        if (numero % 2 == 0) {
            pushLista(paresLista, numero);
            pushArray(paresArray, numero);
        } else {
            pushLista(imparesLista, numero);
            pushArray(imparesArray, numero);
        }

        anterior = numero;
        cabecalho(anterior);
        cout << "-- Pares: "   << countLista(paresLista)
             << " | Impares: " << countLista(imparesLista) << endl;
        cout << "--------------------------" << endl;
    }

    cout << endl;
    cout << "-- LISTA ENCADEADA -------" << endl;
    cout << "-- PARES (decrescente):" << endl;
    while (!isEmptyLista(paresLista)) {
        cout << popLista(paresLista) << endl;
    }
    cout << "-- IMPARES (decrescente):" << endl;
    while (!isEmptyLista(imparesLista)) {
        cout << popLista(imparesLista) << endl;
    }

    cout << endl;
    cout << "-- VETOR -----------------" << endl;
    cout << "-- PARES (decrescente):" << endl;
    while (!isEmptyArray(paresArray)) {
        cout << popArray(paresArray) << endl;
    }
    cout << "-- IMPARES (decrescente):" << endl;
    while (!isEmptyArray(imparesArray)) {
        cout << popArray(imparesArray) << endl;
    }

    freePilhaLista(paresLista);
    freePilhaLista(imparesLista);
    freePilhaArray(paresArray);
    freePilhaArray(imparesArray);

    return 0;
}