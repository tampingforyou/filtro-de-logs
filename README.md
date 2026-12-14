![etapa 4 de 7](https://img.shields.io/badge/etapa-04%20%2F%2007-FF405B?style=flat-square)

# filtro de logs

quando o mesmo erro aparece mil vezes no log, quero saber quantas vezes ele apareceu de uma vez só.

cada linha começa com o tempo em milissegundos, seguido de um espaço e da mensagem. deixa os tempos em ordem crescente. o programa agrupa mensagens iguais e mostra o maior número de ocorrências em um segundo.

no `exemplo.txt`, a textura falha quatro vezes. três dessas falhas acontecem nos primeiros 450 ms.

## como rodar

uso o terminal de desenvolvedor do Visual Studio 2022 (cmd), com C++20 e CMake 3.20 ou mais recente.

```cmd
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
build\Release\filtro-de-logs.exe exemplo.txt
```

pra rodar os testes, usa `ctest --test-dir build -C Release --output-on-failure`.

