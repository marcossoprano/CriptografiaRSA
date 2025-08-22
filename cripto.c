#include <stdio.h>
#include <stdlib.h>
#include <string.h>




#ifdef _WIN32
#include <direct.h>
#define mkdir_p(dir) _mkdir(dir)
#else
#include <sys/stat.h>
#define mkdir_p(dir) mkdir(dir, 0755)
#endif




unsigned long long calcular_potencia_modular(unsigned long long base, unsigned long long exp, unsigned long long mod)
{
    unsigned long long resultado = 1;
    while (exp > 0)
    {
        if (exp % 2 == 1)
        {
            resultado = (resultado * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return resultado;
}




int eh_primo(unsigned long long n)
{
    if (n <= 1)
        return 0;
    if (n <= 3)
        return 1;
    if (n % 2 == 0 || n % 3 == 0)
        return 0;




    for (unsigned long long i = 5; i * i <= n; i += 6)
    {
        if (n % i == 0 || n % (i + 2) == 0)
            return 0;
    }
    return 1;
}




unsigned long long calcular_mdc(unsigned long long a, unsigned long long b)
{
    while (b != 0)
    {
        unsigned long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}










unsigned long long calcular_inverso_modular(unsigned long long e, unsigned long long a) {
    long long d = 0, aux_d = 1;
    long long r = (long long)a, aux_r = (long long)e;


    while (aux_r != 0) {      
        //monta o algoritmo de euclides
        long long q = r / aux_r;    
        long long tmp = d - q * aux_d;
        d = aux_d;
        aux_d = tmp;


       //"desfaz o algoritmo de euclides"
        long long tmp2 = r - q * aux_r;
        r = aux_r;
        aux_r = tmp2;
    }


    if (r > 1) return 0;
    if (d < 0) d += a;


    return (unsigned long long)d;
}




unsigned long long converter_caractere(char c)
{
    return (unsigned long long)c; // Usa valor ASCII diretamente
}

char converter_numero(unsigned long long num)
{
    if (num >= 32 && num <= 126) // Caracteres imprimíveis da tabela ASCII
        return (char)num;
    else
        return '?';
}




void gerar_chave_publica()
{
    unsigned long long p, q, n, a, e, d;




    printf("Digite o valor de P (primo): ");
    scanf("%llu", &p);
    printf("Digite o valor de Q (primo): ");
    scanf("%llu", &q);
    printf("Digite o valor de E (coprimo com (P-1)*(Q-1)): ");
    scanf("%llu", &e);




    if (!eh_primo(p) || !eh_primo(q))
    {
        printf("Erro: P e Q devem ser primos!\n");
        return;
    }




    n = p * q;
    a = (p - 1) * (q - 1);




    if (calcular_mdc(e, a) != 1)
    {
        printf("Erro: E deve ser coprimo com a = (P-1)*(Q-1)!\n");
        return;
    }




    d = calcular_inverso_modular(e, a);
    if (d == 0)
    {
        printf("Erro: não foi possível calcular o inverso modular!\n");
        return;
    }




    mkdir_p("Chaves Publicas");




    FILE *arquivo = fopen("Chaves Publicas/chave_publica.txt", "w");
    if (arquivo)
    {
        fprintf(arquivo, "n = %llu e = %llu", n, e);
        fclose(arquivo);
        printf("Chave pública salva em Chaves Publicas/chave_publica.txt\n");
    }
    else
    {
        printf("Erro ao criar arquivo de chave pública!\n");
    }
}




void encriptar()
{
    unsigned long long n, e;
    char mensagem[1000];




    printf("Digite o valor de N: ");
    scanf("%llu", &n);
    printf("Digite o valor de E: ");
    scanf("%llu", &e);
    printf("Digite a mensagem para encriptar: ");
    scanf(" %[^\n]", mensagem);




    mkdir_p("Mensagens");




    FILE *arquivo = fopen("Mensagens/mensagem_encriptada.txt", "w");
    if (arquivo)
    {
        for (int i = 0; mensagem[i] != '\0'; i++)
        {
            unsigned long long caractere = converter_caractere(mensagem[i]);
            unsigned long long caractere_encriptado = calcular_potencia_modular(caractere, e, n);
            fprintf(arquivo, "%llu ", caractere_encriptado);
        }
        fclose(arquivo);
        printf("Mensagem encriptada salva em Mensagens/mensagem_encriptada.txt\n");
    }
    else
    {
        printf("Erro ao criar arquivo mensagem_encriptada.txt\n");
    }
}




void desencriptar()
{
    unsigned long long p, q, e, n, a, d;
    char mensagem_encriptada[10000];




    printf("Digite o valor de P: ");
    scanf("%llu", &p);
    printf("Digite o valor de Q: ");
    scanf("%llu", &q);
    printf("Digite o valor de E: ");
    scanf("%llu", &e);




    n = p * q;
    a = (p - 1) * (q - 1);
    d = calcular_inverso_modular(e, a);
    if (d == 0)
    {
        printf("Erro ao calcular D!\n");
        return;
    }




    printf("Digite a mensagem encriptada (números separados por espaço): ");
    scanf(" %[^\n]", mensagem_encriptada);




    mkdir_p("Mensagens");




    FILE *arquivo = fopen("Mensagens/mensagem_desencriptada.txt", "w");
    if (arquivo)
    {
        char *token = strtok(mensagem_encriptada, " ");
        while (token != NULL)
        {
            unsigned long long numero = strtoull(token, NULL, 10);
            unsigned long long resultado = calcular_potencia_modular(numero, d, n);
            char caractere = converter_numero(resultado);
            fprintf(arquivo, "%c", caractere);
            printf("%c", caractere);
            token = strtok(NULL, " ");
        }
        fclose(arquivo);
        printf("\nMensagem desencriptada salva em Mensagens/mensagem_desencriptada.txt\n");
    }
    else
    {
        printf("Erro ao criar arquivo mensagem_desencriptada.txt\n");
    }
}




int main()
{
    int opcao;




    do
    {
        printf("\nMenu:\n");
        printf("1. Gerar chave pública\n");
        printf("2. Encriptar mensagem\n");
        printf("3. Desencriptar mensagem\n");
        printf("4. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);




        switch (opcao)
        {
        case 1:
            gerar_chave_publica();
            break;
        case 2:
            encriptar();
            break;
        case 3:
            desencriptar();
            break;
        case 4:
            printf("Saindo...\n");
            break;
        default:
            printf("Opção inválida!\n");
        }
    } while (opcao != 4);




    return 0;
}



