# REINO DIGITAL — ESPECIFICAÇÃO PROFUNDA DE HARDWARE R1

**Documento:** 16_HARDWARE_PLATAFORMA_R1_v1.0  
**Status:** referência de engenharia para prototipagem  
**Data:** 2026-10-01  
**Função:** transformar o conceito do REINO em uma plataforma física persistente, soberana, multirrede e aberta a desenvolvimento.

---

## 1. Objetivo do hardware

O aparelho REINO não deve ser tratado como um console convencional. Sua função principal é **manter, proteger, executar e conectar um Reino Digital persistente pertencente a um proprietário**.

O hardware precisa cumprir simultaneamente seis papéis:

1. computador de uso geral;
2. servidor persistente do Reino;
3. estação local de execução de jogos e experiências;
4. nó de rede;
5. gateway de proximidade/território;
6. plataforma aberta para desenvolvimento.

A regra arquitetural central é:

> **o jogo é uma aplicação do Reino; o Reino é a unidade persistente de propriedade e conectividade.**

---

# 2. Princípios de projeto

### 2.1 Persistência

O Reino deve sobreviver a:

- reinicialização;
- atualização do sistema;
- perda de Internet;
- perda temporária de outros nós;
- substituição do hardware, mediante recuperação autorizada.

### 2.2 Propriedade

O hardware possui uma identidade própria, mas o Reino não deve ficar criptograficamente preso de forma irreversível ao circuito físico.

Separar:

`Device_ID` ≠ `Realm_ID` ≠ `Owner_ID` ≠ `Player_ID`

### 2.3 Multirrede

O aparelho deve ser capaz de usar diferentes meios de comunicação sem alterar o modelo lógico do RNP.

### 2.4 Expansibilidade

O R1 deve ser deliberadamente maior e mais aberto do que o produto comercial, facilitando instrumentação, substituição de componentes e desenvolvimento.

### 2.5 Segurança por camadas

A segurança não deve depender de um único componente nem de um único protocolo.

---

# 3. Arquitetura física de referência

```text
                 ┌─────────────────────────────────────┐
                 │              REINO CORE              │
                 │                                     │
                 │  CPU/GPU ─ RAM ─ NVMe ─ TPM         │
                 │       │            │                │
                 │       └──── REALM HOST ────┐        │
                 │                            │        │
                 │         RNP CORE           │        │
                 │                            │        │
                 │  ┌─────────┬────────┬──────┴───┐    │
                 │  │ Ethernet│ Wi-Fi  │  LoRa    │    │
                 │  └─────────┴────────┴──────────┘    │
                 │         │        │        │         │
                 │        GAME     GAME   PRESENÇA     │
                 └──────────┬────────┬───────┬──────────┘
                            │        │       │
                         LAN/WAN   LAN     RF
                            │        │       │
                       ┌────┴──┐  ┌──┴──┐  ┌─┴──────┐
                       │ Edge  │  │Dev  │  │Beacon │
                       │ Node  │  │Node │  │ LoRa  │
                       └───────┘  └─────┘  └────────┘
```

---

# 4. Plataforma computacional R1

## 4.1 CPU de referência

**AMD Ryzen 7 8700G** como plataforma de laboratório inicial.

Características oficiais relevantes:

- arquitetura Zen 4;
- 8 núcleos;
- 16 threads;
- boost de até 5,1 GHz;
- TDP padrão de 65 W;
- Radeon 780M integrada;
- x86-64;
- PCIe 4.0;
- DDR5;
- virtualização da plataforma;
- instruções AES/SHA e extensões vetoriais modernas.

A Radeon 780M possui 12 unidades de computação. Isso fornece uma capacidade gráfica suficiente para validar a plataforma e um primeiro jogo sem tornar a GPU dedicada um requisito do laboratório.

**Referência:** AMD, especificação oficial do Ryzen 7 8700G.

## 4.2 Por que x86-64 no R1

Para o laboratório, x86-64 tem vantagens práticas:

- grande compatibilidade com ferramentas de desenvolvimento;
- facilidade para engines e bibliotecas existentes;
- proximidade com o ecossistema PC;
- disponibilidade de virtualização madura;
- possibilidade de adicionar GPU PCIe posteriormente.

Isso não congela a arquitetura comercial em x86. O RealmOS deve manter uma camada de abstração capaz de migrar para ARM64 ou outros SoCs em uma revisão posterior.

---

# 5. Memória

## R1 recomendado

**32 GB DDR5, 2 × 16 GB**.

## R1-DEV

**64 GB DDR5, 2 × 32 GB** para desenvolvimento de servidores, múltiplos nós virtuais, containers, engines e testes de falha.

## Funções da RAM

Além do jogo, a RAM pode conter simultaneamente:

- Realm Host;
- RNP daemon;
- banco local;
- journal;
- cache de assets;
- serviços de descoberta;
- observabilidade;
- containers;
- máquinas virtuais;
- ferramentas de desenvolvimento.

---

# 6. Armazenamento persistente

O armazenamento é um componente de primeira classe do REINO.

## Configuração R1

### NVMe A — sistema

**1 TB NVMe TLC**.

Conteúdo:

- RealmOS Dev;
- SDK;
- ferramentas;
- containers;
- aplicações auxiliares.

### NVMe B — Reino

**2 TB NVMe TLC**.

Conteúdo:

- estado do Reino;
- jogos;
- assets;
- snapshots;
- journal;
- usuários;
- backups locais.

## R1-DEV

2 × 2 TB NVMe, com possibilidade de:

- espelhamento;
- sistema separado dos dados;
- laboratório de recuperação;
- teste de corrupção controlada.

---

# 7. Modelo de persistência

Não escrever o estado completo do mundo a cada frame.

Usar um modelo de log + checkpoint:

```text
evento
  ↓
append-only journal
  ↓
checkpoint periódico
  ↓
snapshot
```

Exemplo:

```text
PLAYER_ENTER
ITEM_PICKED
DOOR_OPENED
MATCH_FINISHED
REWARD_GRANTED
```

Os eventos formam uma trilha de reconstrução.

## Vantagens

- menor escrita aleatória;
- recuperação após crash;
- auditoria;
- rollback de estado;
- replicação futura;
- sincronização entre nós.

---

# 8. Organização do armazenamento

```text
/realm/
  manifest/
  identity/
  owner/
  state/
  journal/
  snapshots/
  experiences/
  assets/
  users/
  permissions/
  territory/
  telemetry/
  logs/
  backups/
```

A identidade criptográfica e as permissões devem ter proteção adicional e nunca depender de arquivos de texto simples como fonte de confiança.

---

# 9. Banco de dados

## MVP

Usar **SQLite com WAL** ou tecnologia local equivalente.

Funções:

- metadados;
- jogadores;
- permissões;
- referências para assets;
- estado administrativo;
- topologia da malha.

O log de gameplay pode permanecer em armazenamento append-only.

## Evitar no MVP

Não começar com um banco distribuído complexo.

Primeiro validar:

`1 Core → 2 jogadores → 3 nós`.

A distribuição avançada pode ser adicionada depois.

---

# 10. Identidade e soberania

## 10.1 Device Identity

Cada aparelho recebe uma identidade única.

```text
Device_ID
Device_Public_Key
Device_Attestation
```

A chave privada deve ser mantida em um TPM 2.0 ou mecanismo de raiz de confiança equivalente.

## 10.2 Realm Identity

Cada Reino recebe uma identidade própria.

```text
Realm_ID
Realm_Public_Key
Realm_Metadata
```

## 10.3 Owner Authority

O proprietário possui uma autoridade criptográfica sobre o Reino.

Essa autoridade deve poder ser migrada para outro hardware de forma controlada.

## 10.4 Player Identity

Jogadores podem possuir identidades locais ou globais, conforme a implementação da plataforma.

---

# 11. TPM / raiz de confiança

O R1 deve prever **TPM 2.0** ou solução equivalente.

Funções:

- secure boot;
- measured boot;
- armazenamento protegido de chaves;
- atestação futura;
- desbloqueio condicionado ao estado íntegro;
- identidade do dispositivo;
- proteção contra extração trivial de segredos.

O TPM é uma âncora de confiança; ele não substitui o sistema criptográfico do RNP.

---

# 12. Secure Boot e atualização

Cadeia de inicialização:

```text
Firmware
  ↓
Bootloader assinado
  ↓
Kernel assinado
  ↓
RealmOS
  ↓
serviços assinados
```

Usar sistema A/B para atualização:

```text
SLOT A = ativo
SLOT B = atualização

A → update B → boot B → health check

falhou → rollback A
```

O update do sistema deve ser separado dos dados do Reino.

---

# 13. Recuperação e migração

O proprietário precisa conseguir restaurar o Reino em um novo dispositivo.

Fluxo MVP:

```text
Reino original
   ↓
backup autenticado
   ↓
Owner Recovery
   ↓
novo Core
   ↓
verificação
   ↓
restauração
```

O Reino não deve depender de uma única caixa física.

Versão futura pode usar recuperação `2-de-3`, com:

- dispositivo do proprietário;
- chave física externa;
- backup/guardian.

---

# 14. Ethernet

**2.5 GbE** é a interface LAN de referência.

Usos:

- multiplayer local;
- sincronização de nós;
- backup;
- desenvolvimento;
- transferência de grandes assets;
- atualização.

Ethernet será o transporte de referência nos testes de desempenho do R1.

---

# 15. Wi-Fi

O R1 deve usar módulo **Wi-Fi 6E ou superior**, condicionado à disponibilidade e ao custo do módulo escolhido.

Funções:

- acesso doméstico;
- multiplayer local;
- acesso remoto;
- conexão de dispositivos móveis;
- descoberta local;
- transferência de assets.

Não amarrar o RNP a uma geração específica de Wi-Fi.

---

# 16. Bluetooth / BLE

Funções:

- controles;
- periféricos;
- beacons de proximidade;
- configuração inicial;
- sensores de baixo consumo;
- descoberta auxiliar.

BLE é plano de sinalização/periféricos, não canal primário de gameplay.

---

# 17. LoRa

O hardware deve prever um rádio LoRa sub-GHz modular.

Família de referência:

**Semtech SX126x/SX12xx ou sucessor compatível**, sujeito a disponibilidade, região e projeto de RF.

## Funções LoRa

- beacon territorial;
- presença;
- descoberta resumida;
- comando de baixa taxa;
- telemetria;
- wake-up;
- sinalização de evento.

## Não utilizar LoRa para

- vídeo;
- áudio de alta taxa;
- download de jogo;
- sincronização por frame;
- gameplay contínuo.

A LoRa Alliance documenta LoRaWAN como protocolo otimizado para dispositivos de baixa potência e arquitetura normalmente organizada em `end-device → gateway → network server`. Portanto, o projeto separa claramente LoRa P2P de LoRaWAN.

---

# 18. Dois perfis LoRa do REINO

## RNP-LR-P2P

Perfil experimental do RNP usando LoRa ponto-a-ponto.

```text
NODE A ←──── rádio LoRa ────→ NODE B
```

Uso principal:

- descoberta;
- presença;
- eventos territoriais;
- experiências experimentais de malha.

## RNP-LW

Integração com LoRaWAN:

```text
NÓ
 ↓
LoRa
 ↓
Gateway
 ↓
LoRaWAN Network Server
 ↓
RNP Gateway
 ↓
Realm
```

A arquitetura não deve afirmar que LoRaWAN é uma mesh P2P. São modelos diferentes.

---

# 19. Rádio UWB

Opcional no R1.

Prever uma interface de expansão para futura implementação.

Possíveis funções:

- estimativa de distância relativa;
- presença espacial;
- zonas físicas mais precisas;
- experiências de proximidade.

UWB é complementar a LoRa, não substituto.

---

# 20. LTE/5G

Opcional em revisão futura.

Um slot M.2 para modem pode fornecer:

- conexão de emergência;
- instalações sem Internet fixa;
- transporte remoto alternativo;
- mobilidade.

Não é requisito do primeiro protótipo.

---

# 21. Plano lógico de comunicações

O RNP deve abstrair transporte em classes:

```text
G = Gameplay
C = Control
P = Presence
B = Backup
D = Development
```

### G — Gameplay

Ethernet / Wi-Fi / Internet.

### C — Control

QUIC/TLS ou TCP/TLS.

### P — Presence

LoRa / BLE / UWB.

### B — Backup

Ethernet / Wi-Fi / Internet / celular futuro.

### D — Development

Ethernet / USB / SSH / serial / debug.

---

# 22. O conceito de canal duplo

Um jogador pode ser detectado por LoRa e jogar por Wi-Fi.

```text
                      LoRa
                        │
                 REALM_PRESENT
                        │
                        ▼
                 autorização RNP
                        │
                        ▼
                Wi-Fi / Ethernet
                        │
                        ▼
                   gameplay
```

Isso transforma a rede de baixa taxa em camada territorial e reserva a banda larga para o que realmente precisa dela.

---

# 23. Portas físicas do R1

Mínimo:

- 1 × HDMI 2.1 ou DisplayPort equivalente;
- 1 × USB-C;
- 3–4 × USB-A;
- 1 × Ethernet 2.5 GbE;
- alimentação;
- M.2 NVMe;
- M.2 para Wi-Fi/Bluetooth;
- interface para LoRa;
- UART para debug;
- SPI/I2C/GPIO para expansão;
- slot PCIe de expansão.

---

# 24. Expansão elétrica

A placa de referência deve disponibilizar:

- PCIe;
- USB interno;
- I2C;
- SPI;
- UART;
- GPIO;
- linhas de alimentação auxiliares.

Objetivo: permitir pesquisa e criação de módulos sem redesenhar a placa inteira.

---

# 25. Formato físico

## R1

Preferência:

**Mini-ITX ou placa equivalente compacta em gabinete de bancada.**

Não miniaturizar excessivamente no estágio de pesquisa.

Prioridades:

1. acessibilidade;
2. refrigeração;
3. troca de componentes;
4. medição;
5. expansão;
6. manutenção.

## C1

Após validação, migrar para PCB própria e gabinete dedicado.

---

# 26. Refrigeração

A plataforma de referência deve ser projetada para cerca de 100–120 W de dissipação de pico, com margem térmica.

Orçamento conceitual:

```text
CPU/APU            ~65 W
placa + RAM        ~20–30 W
NVMe + rádios      ~5–10 W
USB/periféricos    ~10–20 W
margem              ~20–30 W
```

Componentes:

- dissipador ativo;
- fan PWM;
- controle de ventilação;
- sensores térmicos;
- política de throttling conhecida.

---

# 27. Fonte de alimentação

R1:

**120–180 W**, dependendo da placa, periféricos e eventual GPU de teste.

A fonte comercial deverá ser redimensionada após congelamento do SoC e da GPU da SKU final.

---

# 28. GPU

## R1

GPU integrada Radeon 780M.

## R1-EXP

Slot PCIe disponível para GPU dedicada.

## C1

Possíveis SKUs:

- REINO Base;
- REINO Game;
- REINO Developer.

---

# 29. RealmOS Dev

O sistema inicial deve ser baseado em Linux para acelerar o desenvolvimento.

Perfil recomendado de laboratório:

- Linux x86-64;
- kernel com suporte a rede moderna;
- Vulkan/OpenGL/Mesa;
- containers;
- virtualização;
- ferramentas de desenvolvimento.

A imagem final do produto poderá evoluir para um `RealmOS` próprio, mantendo o mesmo contrato de APIs.

---

# 30. Serviços do sistema

Separar o software em serviços:

```text
realm-init
realm-host
rnpd
realm-auth
realm-storage
realm-discovery
realm-territory
realm-update
realm-backup
realm-observer
realm-sdk
```

---

# 31. realm-host

Coração do Reino.

Responsabilidades:

- carregar o Manifest;
- manter estado;
- executar regras do mundo;
- autorizar sessões;
- iniciar experiências;
- coordenar nós;
- gerar snapshots.

---

# 32. rnpd

Daemon do RNP.

Responsável por:

- descoberta;
- handshake;
- sessão;
- capabilities;
- mensagens;
- transporte;
- reconexão;
- seleção de caminho.

---

# 33. realm-territory

Serviço que abstrai a camada física.

Eventos:

```text
NODE_DETECTED
NODE_AUTHENTICATED
PLAYER_NEAR
PLAYER_LEFT
BEACON_SEEN
ZONE_ENTER
ZONE_EXIT
NODE_LOST
NODE_RETURNED
```

Esses eventos podem desencadear mecânicas do jogo.

---

# 34. Containers e sandbox

Experiências não devem receber acesso irrestrito ao sistema.

MVP:

- namespaces;
- cgroups;
- seccomp;
- filesystem isolado;
- capabilities do sistema.

Experiências de maior privilégio podem posteriormente usar VM/microVM.

---

# 35. Virtualização e simulador

Um único R1 deve conseguir simular vários nós virtuais.

```text
HOST FÍSICO
   │
   ├── NODE 01
   ├── NODE 02
   ├── NODE 03
   └── NODE 04
```

Isso permite testar a malha antes de construir vários aparelhos.

Modo:

`SIM_MODE=true`

Funções:

- latência artificial;
- perda de pacotes;
- queda de nós;
- partição de rede;
- recuperação;
- carga simultânea.

---

# 36. Interface para desenvolvedores

O R1 deve incluir:

- SSH;
- CLI;
- Web UI local;
- logs estruturados;
- métricas;
- API REST/gRPC local;
- WebSocket/event stream;
- serial console;
- debug.

O desenvolvedor deve ser capaz de criar um Reino sem depender de serviços proprietários externos.

---

# 37. SDK

A plataforma deve expor inicialmente:

```text
Realm API
Identity API
Experience API
Storage API
RNP API
Territory API
Node API
Telemetry API
```

Exemplo conceitual:

```text
realm.on("ZONE_ENTER", callback)
realm.players.list()
realm.nodes.list()
realm.capability.issue(...)
realm.snapshot.create()
```

---

# 38. Segurança de aplicações

Uma experiência deve declarar permissões.

Exemplo:

```text
GAME X

Pode:
✓ ler área pública
✓ usar rede autorizada
✓ acessar seu save
✓ criar sessão

Não pode:
✗ ler chave do Reino
✗ acessar outro jogo
✗ ler dados privados de outro jogador
✗ modificar firmware
```

---

# 39. Atualizações do Realm

Separar:

`OS UPDATE` ≠ `REALM UPDATE` ≠ `GAME UPDATE`

Uma falha em uma atualização de jogo nunca deve comprometer a identidade e os dados administrativos do Reino.

---

# 40. Falha de energia

O sistema deve usar:

- WAL;
- journal;
- checkpoints atômicos;
- snapshots.

Um mecanismo UPS/supercapacitor pode ser adicionado posteriormente para permitir flush e shutdown seguro.

---

# 41. Backup

Mínimo:

1. backup local externo;
2. backup em outro nó;
3. backup remoto opcional.

O formato de backup deve ser documentado e verificável.

Não usar nuvem proprietária como único mecanismo de recuperação.

---

# 42. Nós territoriais

A arquitetura física deve distinguir três famílias:

## Core Node

Executa o Reino principal.

## Edge Node

Executa funções/experiências próximas do jogador.

## Beacon

Fornece presença e sinalização de baixo consumo.

---

# 43. Beacon RNP

Hardware futuro de baixo custo:

- microcontrolador;
- LoRa;
- BLE;
- opcional Wi-Fi;
- flash pequena;
- alimentação USB/bateria.

Não executa gameplay pesado.

Representa uma presença territorial.

---

# 44. Edge Node

Pode ser baseado em CM5 ou SoC equivalente.

O Raspberry Pi Compute Module 5 possui BCM2712 quad-core Cortex-A76 a 2,4 GHz, opções de 2/4/8/16 GB, opções eMMC, Wi-Fi dual-band/Bluetooth 5.0, Gigabit Ethernet e PCIe Gen 2 x1; isso o torna adequado como plataforma de laboratório para Edge Node. 

Referência: Raspberry Pi, documentação oficial do Compute Module 5.

Arquitetura de laboratório:

```text
REINO CORE
   │
   ├── Ethernet/Wi-Fi
   │
   └── CM5 EDGE
         ├── LoRa
         └── BLE
```

---

# 45. Território

O Reino pode ter uma topologia:

```text
              EDGE B
                │
                │
BEACON A ─── CORE ─── EDGE C
                │
                │
              BEACON D
```

O tamanho físico do território não é definido somente por potência de rádio.

Ele é resultado de:

`nós + cobertura + autorização + regras do Reino`.

---

# 46. Segurança territorial

A presença física não deve ser a única condição de acesso.

Modelo:

```text
presença
+
identidade
+
capability
+
regra da zona
+
estado do Reino
=
ACESSO
```

Assim, alguém pode estar fisicamente próximo e ainda assim não ter autorização.

---

# 47. Fluxo de acesso presencial

```text
1. Beacon/Node anuncia presença
2. dispositivo visitante descobre Reino
3. visitante solicita acesso
4. Realm verifica identidade/capability
5. Core libera sessão
6. Wi-Fi/Ethernet inicia gameplay
7. LoRa continua podendo sinalizar presença
```

---

# 48. Fluxo de acesso remoto

```text
jogador remoto
      ↓
Internet
      ↓
RNP gateway/relay
      ↓
Realm Core
      ↓
sessão
```

A mesma experiência deve poder usar diferentes transportes quando possível.

---

# 49. Requisito de interoperabilidade

O RNP deve possuir uma camada de abstração:

```text
Application
    ↓
RNP
    ↓
Transport Abstraction
    ├── QUIC
    ├── TCP/TLS
    ├── LAN
    ├── LoRa P2P
    ├── LoRaWAN bridge
    └── future transports
```

A aplicação não deve saber se uma mensagem de presença chegou por LoRa ou por outro transporte autorizado.

---

# 50. Medições do R1

## Computação

- utilização CPU;
- utilização GPU;
- RAM;
- temperatura;
- consumo.

## LAN/Wi-Fi

- RTT;
- jitter;
- throughput;
- perda;
- tempo de reconexão.

## LoRa

- RSSI;
- SNR;
- taxa de perda;
- tempo de descoberta;
- falsos positivos;
- consumo energético.

## Persistência

- tempo de checkpoint;
- recuperação pós-crash;
- tamanho do snapshot;
- eventos perdidos;
- tempo de restore.

---

# 51. Critérios de aceitação do hardware R1

O R1 é considerado funcional quando conseguir:

1. inicializar o sistema;
2. gerar Device Identity;
3. criar Realm Identity;
4. registrar Owner Authority;
5. persistir dados;
6. reiniciar sem perda de estado;
7. hospedar uma experiência;
8. aceitar um segundo jogador;
9. jogar via Ethernet;
10. jogar via Wi-Fi;
11. detectar presença por LoRa;
12. autorizar uma capability;
13. perder e recuperar um Edge Node;
14. fazer backup;
15. restaurar em novo aparelho;
16. simular pelo menos quatro nós virtuais.

---

# 52. Primeiro laboratório físico

Lista de referência:

```text
1 × REINO CORE R1
1 × PC de desenvolvimento
1 × Edge Node
1 × LoRa Beacon
1 × switch 2.5 GbE
1 × roteador Wi-Fi
1 × controle Bluetooth
1 × instrumentos básicos de medição
```

---

# 53. Experimento mínimo decisivo

```text
             REINO CORE
             /    |    \
        Wi-Fi  Ethernet  LoRa
           |       |       |
        jogador   Edge    Beacon
                    |
                    └── experiência
```

Sequência:

`PRESENÇA → DESCOBERTA → AUTORIZAÇÃO → CANAL RÁPIDO → GAMEPLAY`

Esse experimento demonstra a tese central da plataforma.

---

# 54. R1 versus C1

| Item | R1 laboratório | C1 produto piloto |
|---|---|---|
| PCB | comercial | própria |
| CPU | x86-64 referência | a definir por custo/consumo |
| RAM | DIMM | integrada ou SODIMM |
| SSD | substituível | M.2/eMMC conforme SKU |
| LoRa | módulo | RF integrada/validada |
| TPM | plataforma TPM | raiz de confiança definida |
| gabinete | bancada | dedicado |
| debug | aberto | protegido |
| expansão | alta | moderada |
| objetivo | provar conceito | provar produto |

---

# 55. Evolução para produto

```text
R0  PC comum
 ↓
R1  Core de laboratório
 ↓
R1-E Edge Node + Beacon
 ↓
C1  PCB própria
 ↓
C2  produto comercial
```

---

# 56. Decisões de engenharia congeladas para o R1

1. O aparelho principal é `REINO CORE`.
2. O Reino é persistente.
3. Device Identity, Realm Identity e Owner Authority são entidades distintas.
4. O Reino é migrável mediante autorização.
5. x86-64 é a plataforma de laboratório.
6. O armazenamento do Reino é separado do sistema.
7. Ethernet é transporte de referência.
8. Wi-Fi é transporte sem fio principal.
9. Bluetooth/BLE é auxiliar.
10. LoRa é plano territorial/controle de baixa taxa.
11. LoRa P2P e LoRaWAN são tratados como perfis diferentes.
12. Gameplay não depende de LoRa.
13. UWB é previsto como expansão.
14. LTE/5G é expansão futura.
15. R1 deve ser uma plataforma de desenvolvimento aberta.
16. Containers/sandbox fazem parte da plataforma.
17. O sistema deve possuir modo simulador de múltiplos nós.
18. O hardware comercial só será desenhado após a validação do R1.

---

# 57. Questões em aberto

Estas questões não devem ser escondidas; devem virar itens de pesquisa:

### Q1 — SoC comercial
Qual arquitetura entrega melhor relação custo/desempenho/consumo para C1?

### Q2 — GPU
GPU integrada será suficiente para a categoria de jogos pretendida?

### Q3 — RF
Quais bandas e módulos serão usados no Brasil e nos mercados de exportação?

### Q4 — Topologia LoRa
O território utilizará LoRa P2P, LoRaWAN, ou ambos?

### Q5 — Segurança
Qual será a política completa de attestation e recuperação?

### Q6 — Sandbox
Containers serão suficientes para experiências de terceiros ou microVM será obrigatória para determinadas classes?

### Q7 — Multiplayer
Qual parte do estado poderá ser executada em Edge Nodes sem comprometer autoridade do Core?

### Q8 — Comercial
Quais capacidades serão padrão e quais serão licenciáveis como SDK/serviço?

---

# 58. Decisão final da especificação R1

O REINO CORE deve ser entendido como uma **infraestrutura computacional pessoal para mundos persistentes**.

Ele reúne:

```text
COMPUTAÇÃO
+
PERSISTÊNCIA
+
IDENTIDADE
+
SEGURANÇA
+
MULTIRREDE
+
TERRITÓRIO
+
DESENVOLVIMENTO
```

A arquitetura ideal não é simplesmente:

`console → jogos`

mas:

`hardware → RealmOS → Reino → experiências → território → outros Reinos`.

Essa distinção deve permanecer estável durante todo o desenvolvimento do produto.

---

# 59. Referências técnicas iniciais

- AMD — Ryzen 7 8700G, especificações oficiais: https://www.amd.com/en/products/processors/desktops/ryzen/8000-series/amd-ryzen-7-8700g.html
- Raspberry Pi — Compute Module 5, especificações oficiais: https://www.raspberrypi.com/products/compute-module-5/
- LoRa Alliance — LoRaWAN Specification v1.1: https://lora-alliance.org/resource_hub/lorawan-specification-v1-1/
- LoRa Alliance — LoRaWAN Specification v1.0.4 package: https://lora-alliance.org/resource_hub/lorawan-104-specification-package/
- IETF — QUIC RFC 9000: https://www.rfc-editor.org/rfc/rfc9000
- IETF — TLS 1.3 RFC 8446: https://www.rfc-editor.org/rfc/rfc8446
