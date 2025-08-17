#include <stdio.h>

//entrada_dados - Deseja CONTINUAR, não finalizar, pois está cadastrando dado e pode confudir.
//Na 6, 7, 8, 9 era só chamar a função pesquisar_musica()...
//E no item 6, alterar estoque, era pra somar ou subtrair, não apenas alterar direto.

typedef struct Musicas {
    char nome[20];
    char nomeAutor[20];
    int quantEstoque;
    float preco;
} Musicas;


void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void entrada_dados(Musicas *m1) {
char finalizar;
FILE *arquivo;

arquivo = fopen("daSILVA.txt", "ab");
if (arquivo == NULL) {
    printf("Erro ao abrir arquivo.");
    printf("\n\n Fim.");
}
do {
printf("Digite o nome da musica:\n");
gets(m1->nome);
printf("Digite o nome do autor:\n");
gets(m1->nomeAutor);

printf("Digite a quantidade no estoque:\n");
scanf(" %d", &m1->quantEstoque);
limparBuffer();

printf("Digite o preco:\n");
scanf(" %f", &m1->preco);
limparBuffer();

fwrite(m1, sizeof(Musicas), 1, arquivo);
printf("Os dados foram gravados!!!!");

printf("Deseja finalizar o programa? S/N \n");
scanf(" %c", &finalizar);
limparBuffer();
} while(finalizar != 's' && finalizar != 'S');

printf("Obrigado por utilizar!\n");
fclose(arquivo);

}

void listar_dados(Musicas *m1) {
FILE *arquivo;

 arquivo = fopen("daSILVA.txt", "rb");
    if (arquivo == NULL) {
        printf("Arquivo nao encontrado.\n");
        return;
    }

    while(fread(m1, sizeof(Musicas), 1, arquivo) == 1) {
    if (m1->nome[0] != '*') {
    printf("Musica: %s \n Autor: %s \n Estoque: %d \n Preco: %.2f \n", m1->nome, m1->nomeAutor, m1->quantEstoque, m1->preco);
    }
    }
    fclose(arquivo);

}

void pesquisar_musica(Musicas *m1) {
FILE *arquivo;
char pesquisar[20];
int encontrado = 0;
int i = 0;

arquivo = fopen("daSILVA.txt", "rb");
if (arquivo == NULL) {
    printf("Arquivo nao encontrado.\n");
    return;
}


printf("Digite o nome da musica:");
gets(pesquisar);


if (pesquisar[0] == '\0') {
        printf("Nome da musica nao pode ser vazio... \n");
        fclose(arquivo);
        return;
    }

    while (fread(m1, sizeof(Musicas), 1, arquivo) == 1) {
        int j = 0;
        int strings_iguais = 1;

        while (m1->nome[j] != '\0' && pesquisar[j] != '\0') {
            if (m1->nome[j] != pesquisar[j]) {
                strings_iguais = 0;
                break;
            }
            j++;
        }

        if (strings_iguais == 1 && m1->nome[j] == '\0' && pesquisar[j] == '\0') {
            if (m1->nome[0] != '*') {
            printf("Musica encontrada! \n");
            printf("Musica: %s\n", m1->nome);
            printf("Autor: %s\n", m1->nomeAutor);
            printf("Quantidade em estoque: %d\n", m1->quantEstoque);
            printf("Preco: %.2f\n", m1->preco);
            encontrado = 1;
            break;
            }
        }
    }

    fclose(arquivo);

    if (encontrado == 0) {
        printf("Música '%s' nao encontrada no arquivo.\n", pesquisar);
    }

    return;
}



void pesquisar_autor(Musicas *m1) {
FILE *arquivo;
char pesquisar[20];
char primeira_letra;
int encontrado = 0;
int i = 0;

arquivo = fopen("daSILVA.txt", "rb");
if (arquivo == NULL) {
    printf("Arquivo nao encontrado.\n");
    return;
}

printf("Digite a primeira letra do nome do autor:");
gets(pesquisar);


if (pesquisar[0] == '\0') {
        printf("A primeira letra nao pode ser vazia... \n");
        fclose(arquivo);
        return;
    }

    primeira_letra = pesquisar[0];


    while(fread(m1, sizeof(Musicas), 1, arquivo) == 1) {


    if (m1->nomeAutor[0] != '\0' && m1->nomeAutor[0] == primeira_letra) {
            if (m1->nome[0] != '*') {
            printf("Autor encontrado! \n");
            printf("Autor: %s\n", m1->nomeAutor);
            printf("Musica: %s\n", m1->nome);
            printf("Quantidade em estoque: %d\n", m1->quantEstoque);
            printf("Preco: %.2f\n", m1->preco);
            printf("\n");
            encontrado = 1;
            }

        }
    }

    fclose(arquivo);

    if (encontrado == 0) {
        printf("Autor'%s' nao encontrado no arquivo.\n", pesquisar);
    }

    return;
}

void listar_preco(Musicas *m1) {
FILE *arquivo;
float preco_min, preco_max;
int encontrado = 0;
int i = 0;

arquivo = fopen("daSILVA.txt", "rb");
if (arquivo == NULL) {
    printf("Arquivo nao encontrado.\n");
    return;
}

printf("Digite o preco minimo:");
scanf("%f", &preco_min);
limparBuffer();
printf("Digite o preco maximo:");
scanf("%f", &preco_max);
limparBuffer();

 while (fread(m1, sizeof(Musicas), 1, arquivo) == 1) {
        if (m1->preco >= preco_min && m1->preco <= preco_max && m1->nome[0] != '*') {
            printf("\nMusica: %s\nAutor: %s\nEstoque: %d\nPreco: %.2f\n",
                   m1->nome, m1->nomeAutor, m1->quantEstoque, m1->preco);
            encontrado = 1;
        }
    }


fclose(arquivo);

if (encontrado == 0) {
        printf("Nao encontrado no arquivo.\n");
    }

return;
}

void alterar_estoque(Musicas *m1) {
int quantNova;
int encontrado = 0;
int j = 0;
char pesquisar[20];
FILE *arquivo;

arquivo = fopen("daSILVA.txt", "rb+");
if (arquivo == NULL) {
    printf("Arquivo nao encontrado.\n");
    return;
}


printf("Digite o nome da musica:");
gets(pesquisar);

if (pesquisar[0] == '\0') {
        printf("Nome da musica nao pode ser vazio... \n");
        fclose(arquivo);
        return;
    }



 while (fread(m1, sizeof(Musicas), 1, arquivo) == 1) {
        int j = 0;
        int strings_iguais = 1;

        while (m1->nome[j] != '\0' && pesquisar[j] != '\0') {
            if (m1->nome[j] != pesquisar[j]) {
                strings_iguais = 0;
                break;
            }
            j++;
        }

        if (strings_iguais == 1 && m1->nome[j] == '\0' && pesquisar[j] == '\0') {
            printf("Quantidade em estoque atual: %d\n", m1->quantEstoque);
            printf("Digite nova quantidade: ");
            scanf("%d", &quantNova);
           limparBuffer();
            m1->quantEstoque = quantNova;
            fseek(arquivo, -sizeof(Musicas), SEEK_CUR);
            fwrite(m1, sizeof(Musicas), 1, arquivo);
            printf("Estoque atualizado com sucesso!!!\n");

            encontrado = 1;
            break;
        }


    }

     if (!encontrado) {
         printf("Essa musica nao consta no arquivo!! \n");
        }

  fclose(arquivo);
}


void alterar_preco(Musicas *m1) {
float precoNovo;
int encontrado = 0;
int j = 0;
char pesquisar[20];
FILE *arquivo;

arquivo = fopen("daSILVA.txt", "rb+");
if (arquivo == NULL) {
    printf("Arquivo nao encontrado.\n");
    return;
}


printf("Digite o nome da musica:");
gets(pesquisar);

if (pesquisar[0] == '\0') {
        printf("Nome da musica nao pode ser vazio... \n");
        fclose(arquivo);
        return;
    }



 while (fread(m1, sizeof(Musicas), 1, arquivo) == 1) {
        int j = 0;
        int strings_iguais = 1;

        while (m1->nome[j] != '\0' && pesquisar[j] != '\0') {
            if (m1->nome[j] != pesquisar[j]) {
                strings_iguais = 0;
                break;
            }
            j++;
        }

        if (strings_iguais == 1 && m1->nome[j] == '\0' && pesquisar[j] == '\0') {
            printf("Preco atual: %.2f\n", m1->preco);
            printf("Digite o novo preco: ");
            scanf("%f", &precoNovo);
            getchar();
            m1->preco = precoNovo;
            fseek(arquivo, -sizeof(Musicas), SEEK_CUR);
            fwrite(m1, sizeof(Musicas), 1, arquivo);
            printf("Preco atualizado com sucesso!!!\n");

            encontrado = 1;
            break;
        }


    }

     if (!encontrado) {
         printf("Essa musica nao consta no arquivo!! \n");
        }

  fclose(arquivo);
}


void alterar_dados(Musicas *m1) {
int encontrado = 0;
int j = 0;
char pesquisar[20];
FILE *arquivo;

arquivo = fopen("daSILVA.txt", "rb+");
if (arquivo == NULL) {
    printf("Arquivo nao encontrado.\n");
    return;
}


printf("Digite o nome da musica:");
gets(pesquisar);

if (pesquisar[0] == '\0') {
        printf("Nome da musica nao pode ser vazio... \n");
        fclose(arquivo);
        return;
    }



 while (fread(m1, sizeof(Musicas), 1, arquivo) == 1) {
        int j = 0;
        int strings_iguais = 1;

        while (m1->nome[j] != '\0' && pesquisar[j] != '\0') {
            if (m1->nome[j] != pesquisar[j]) {
                strings_iguais = 0;
                break;
            }
            j++;
        }

        if (strings_iguais == 1 && m1->nome[j] == '\0' && pesquisar[j] == '\0') {
            printf("Digite o novo nome da musica: ");
            gets(m1->nome);

            printf("Digite o novo nome de autor: ");
            gets(m1->nomeAutor);

            printf("Digite a nova quantidade do estoque:");
            scanf("%d", &m1->quantEstoque);
            limparBuffer();

            printf("Digite o novo preco:");
            scanf("%f", &m1->preco);
           limparBuffer();

            fseek(arquivo, -sizeof(Musicas), SEEK_CUR);
            fwrite(m1, sizeof(Musicas), 1, arquivo);
            printf("Preco atualizado com sucesso!!!\n");

            encontrado = 1;
            break;
        }


    }

     if (!encontrado) {
         printf("Essa musica nao consta no arquivo!! \n");
        }

  fclose(arquivo);

}

void excluir_dados(Musicas *m1) {
int encontrado = 0;
int j = 0;
char pesquisar[20];
FILE *arquivo;

arquivo = fopen("daSILVA.txt", "rb+");
if (arquivo == NULL) {
    printf("Arquivo nao encontrado.\n");
    return;
}

printf("Digite o nome da musica que voce deseja excluir:");
gets(pesquisar);

if (pesquisar[0] == '\0') {
        printf("Nome da musica nao pode ser vazio... \n");
        fclose(arquivo);
        return;
    }

while(fread(m1, sizeof(Musicas), 1, arquivo) == 1) {
        int j = 0;
        int strings_iguais = 1;

        while (m1->nome[j] != '\0' && pesquisar[j] != '\0') {
            if (m1->nome[j] != pesquisar[j]) {
                strings_iguais = 0;
                break;
            }
            j++;
        }

        if (strings_iguais == 1 && m1->nome[j] == '\0' && pesquisar[j] == '\0') {
            m1->nome[0] = '*';
            fseek(arquivo, -sizeof(Musicas), SEEK_CUR);
            fwrite(m1, sizeof(Musicas), 1, arquivo);
            printf("Musica excluida com sucesso!!!\n");

            encontrado = 1;
            break;
        }
}

     if (!encontrado) {
         printf("Essa musica nao consta no arquivo!! \n");
}
    fclose(arquivo);


}



void sair() {
printf("Muito obrigado por utilizar nosso software!! o/");
exit(0);

}

int menu(Musicas *m1) {
 do {
    int opcao;
    printf("Bem vindo! O que deseja fazer? \n");
    printf("1 - Entrada de dados \n");
    printf("2 - Listar dados \n");
    printf("3 - Pesquisar musicas \n");
    printf("4 - Pesquisar autor \n");
    printf("5 - Listar por faixa de preco \n");
    printf("6 - Alterar quantidade em estoque \n");
    printf("7 - Alterar preco \n");
    printf("8 - Alterar dados \n");
    printf("9 - Excluir musica \n");
    printf("10 - Saida \n");
    scanf("%d", &opcao);
    limparBuffer();



    switch(opcao) {
case 1:
    entrada_dados(m1);
    break;
case 2:
    listar_dados(m1);
    break;
case 3:
    pesquisar_musica(m1);
    break;
case 4:
    pesquisar_autor(m1);
    break;
case 5:
    listar_preco(m1);
    break;
case 6:
    alterar_estoque(m1);
    break;
case 7:
    alterar_preco(m1);
    break;
case 8:
    alterar_dados(m1);
    break;
case 9:
    excluir_dados(m1);
    break;
case 10:
    sair();
    break;
default:
    printf("Escolha uma opcao do menu!\n");
    }
} while(1);
    return 0;

}


int main() {
 Musicas m1;
 Musicas *ptr = &m1;

menu(&m1);

return 0;
}


