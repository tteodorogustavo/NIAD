# Comparação BFS vs DFS em Labirintos

Trabalho para o processo seletivo do NIAD comparando dois algoritmos de busca em grafos.

## O que é?

Este projeto implementa e compara dois algoritmos:
- **BFS (Busca em Largura)**: usa fila, sempre encontra o caminho mais curto
- **DFS (Busca em Profundidade)**: usa pilha, pode encontrar caminhos mais longos mas usa menos memória

## Como rodar?

1. Instale as dependências:
```bash
pip install matplotlib
pip install networkx
```

2. Acesse o notebook `labirinto_simples.ipynb` no Jupyter

3. Execute as células em ordem

## Arquivos

- `Niad.cpp` - Código original em C++
- `labirinto-niad.ipynb` -  Implementação em Python

## Resultados

Testamos em 3 tipos de grafo:

### Grafo Linha (0-1-2-3-4)
- BFS e DFS acham o mesmo caminho
- Ambos visitam os mesmos nós

### Grafo com Ciclo  
- BFS: caminho mais curto
- DFS: pode ser mais longo dependendo da sorte

### Labirinto 3x3
- BFS: sempre ótimo
- DFS: pode fazer volta desnecessária

## Conclusões

**Use BFS quando:**
- Precisar do melhor caminho
- Memória não for problema

**Use DFS quando:**
- Qualquer caminho serve
- Memória for limitada

## Para fins comparativos e conclusivos:

Os pontos principais são:
1. BFS garante caminho ótimo, DFS não
2. BFS usa mais memória que DFS
3. DFS pode entrar em loop infinito se não cuidar
4. Ambos têm seus usos dependendo do problema

---

Projeto desenvolvido para o primeiro processo seletivo NIAD - 2025/2.