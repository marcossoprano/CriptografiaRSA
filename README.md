

# Projeto Cripto

Este projeto implementa um sistema simples de criptografia RSA em C, permitindo gerar chaves públicas, encriptar e desencriptar mensagens.

## Como rodar

1. Compile o código:
   ```sh
   gcc cripto.c -o cripto
   ```
   Ou, no Windows:
   ```sh
   gcc cripto.c -o cripto.exe
   ```

2. Execute o programa:
   ```sh
   ./cripto
   ```
   Ou, no Windows:
   ```sh
   cripto.exe
   ```

## Menu do programa

Ao rodar, o programa apresenta o seguinte menu:

```
Menu:
1. Gerar chave pública
2. Encriptar mensagem
3. Desencriptar mensagem
4. Sair
Escolha uma opção:
```

## Exemplos de uso

### 1. Gerar chave pública

**Entradas:**
- P: 61
- Q: 53
- E: 17

**Saída esperada:**
```
Chave pública salva em Chaves Publicas/chave_publica.txt
```
O arquivo `Chaves Publicas/chave_publica.txt` conterá:
```
n = 3233 e = 17
```

### 2. Encriptar mensagem

**Entradas:**
- N: 3233
- E: 17
- Mensagem: OI

**Saída esperada:**
```
Mensagem encriptada salva em Mensagens/mensagem_encriptada.txt
```
O arquivo `Mensagens/mensagem_encriptada.txt` conterá números separados por espaço, por exemplo:
```
2790 1310
```

### 3. Desencriptar mensagem

**Entradas:**
- P: 61
- Q: 53
- E: 17
- Mensagem encriptada: 2790 1310

**Saída esperada:**
```
OI
Mensagem desencriptada salva em Mensagens/mensagem_desencriptada.txt
```
O arquivo `Mensagens/mensagem_desencriptada.txt` conterá:
```
OI
```

## Observações

- Os valores de P e Q devem ser primos.
- O valor de E deve ser coprimo com (P-1)*(Q-1).
- O programa salva as chaves e mensagens em pastas específicas.
- Para testar, utilize os exemplos acima ou outros valores primos para P e Q.

