# 🐉 Dragon Guardian

Jogo de RPG textual baseado em turnos desenvolvido em linguagem **C** como projeto semestral da disciplina de **Técnicas de Programação** (Ciência da Computação — UERN).

## 📋 Sobre o Projeto e Requisitos Técnicos

No jogo, você controla **Bartira**, a guardiã do último dragão filhote, explorando regiões para coletar recursos, cumprir missões e enfrentar inimigos até o confronto final no Castelo de Anarok.

O código foi estruturado para aplicar na prática conceitos fundamentais de programação em C:
- **Structs e Ponteiros:** Gerenciamento dos estados e atributos da Guardiã, do Dragão e dos oponentes (`struct Dragon`, `struct Guardian`, `struct Oponentes`).
- **Alocação Dinâmica de Memória:** Uso de `malloc` e `free` para armazenamento dinâmico do nome do dragão.
- **Manipulação de Arquivos:** Sistema completo de salvamento (`salvar`) e carregamento (`carregar`) de progresso em arquivos `.txt` (`fopen`, `fprintf`, `fscanf`, `fclose`).
- **Modularização:** Divisão da lógica em funções específicas para combate, masmorras, inventário, mapa, passagem de dias e missões.
- **Interface no Terminal:** Uso de códigos de escape ANSI para colorização de textos e menus interativos.

## 🚀 Como Compilar e Rodar

O repositório conta com duas versões do código-fonte adaptadas para seus respectivos sistemas operacionais:

1. Clone este repositório e acesse a pasta do projeto:
   ```bash
   git clone [https://github.com/seu-usuario/seu-repositorio.git](https://github.com/seu-usuario/seu-repositorio.git)
   cd seu-repositorio
   ```

### 🐧 No Linux (`dragonguardian_linux.c`)
Utiliza bibliotecas nativas POSIX (`termios.h` e `unistd.h`) para leitura instantânea de teclas e comandos de terminal Linux (`system("clear")`).

1. Compile o código usando o GCC:
   ```bash
   gcc dragonguardian_linux.c -o dragonguardian
   ```
2. Execute o jogo no terminal:
   ```bash
   ./dragonguardian
   ```

### 🪟 No Windows (`dragonguardian.c`)
Utiliza funções específicas do ambiente Windows (`conio.h` e `system("cls")`), podendo ser compilado via MinGW/GCC, Dev-C++ ou Code::Blocks.

1. Compile o código usando o GCC:
   ```bash
   gcc dragonguardian.c -o dragonguardian.exe
   ```
2. Execute o jogo no terminal:
   ```bash
   dragonguardian.exe
   ```

## ⚙️ Como Funciona (Mecânicas Principais)

- **Exploração e Tempo:** Navegação entre 4 regiões (*Planície do Sol Nascente*, *Montanhas Traiçoeiras*, *Lagoa Sombria* e *Baía da Caveira*). Cada deslocamento consome horas do dia e desencadeia encontros aleatórios.
- **Combate em Turnos:** A Guardiã e o Dragão alternam turnos contra inimigos terrestres e aéreos (Zumbi, Esqueleto, Harpia, Gárgula e o chefão Guardião Caveira), utilizando ataques físicos, magias elementais, defesa e itens da mochila.
- **Cuidado e Afinidade:** Ao final de cada dia (24h), é necessário alimentar o dragão e manter sua integridade física. Se a afinidade cair, o dragão torna-se rebelde ou maligno e pode desobedecer durante as batalhas.

## 🛠️ Próximas Mudanças

Melhorias planejadas para equilibrar a progressão e tornar a experiência mais fluida:

- **Balanceamento de Recursos:** Os recursos atualmente são muito escassos, tornando o avanço no jogo praticamente inviável.
  - **Solução:** Aumentar a quantidade e a frequência de recursos dropados após cada confronto.
- **Expansão do Mapa e Exploração:** A missão do Parag ocupa quase todo o mapa atual e dispara o gatilho das *dungeons* constantemente — mesmo podendo recusar a entrada, a repetição torna a coleta de recursos maçante.
  - **Solução:** Criar novos locais e expandir o mapa para separar melhor as áreas de exploração das áreas de missão.
- **Dinâmica das Batalhas:** A necessidade de repetir muitas lutas acaba cansando o jogador ao longo da campanha.
  - **Solução:** Otimizar o fluxo e o balanceamento para tornar os combates mais rápidos.
- **Acerto dos ataques:** É muito frustrante ter chance de erro nos ataques. A batalha já é bem dificil e demorada contra inimigos triviais, adicionar erro deixa o jogo mais frustrante.
  - **Solução:** Excluir taxa de erro e adicionar chance de desvio apenas a inimigos poderosos.
- **Inimigos Poderosos:** Os inimigos comuns são muito poderosos. Não há chance de ir muito longe no jogo.
  - **Solução:** Diminuir poder destrutivo dos inimigos comuns.

## 👨‍💻 Autor

Desenvolvido por **Jean Marota da Silva**
