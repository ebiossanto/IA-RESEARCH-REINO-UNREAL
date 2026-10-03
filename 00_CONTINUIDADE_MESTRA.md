# REINO DIGITAL — Documento de Continuidade Mestra

**Versão:** 1.0  
**Data:** 01/10/2026  
**Status:** DRAFT DE ENGENHARIA  
**Objetivo:** tornar a ideia suficientemente formal para iniciar implementação, testes e pesquisa de produto.

---

## 1. Resumo executivo

O REINO DIGITAL é uma plataforma de videogame em que o aparelho do usuário não é apenas um cliente de jogos: ele é o **host de um mundo digital persistente pertencente ao usuário**.

O proprietário instala experiências, cria áreas públicas e privadas, convida jogadores e define permissões. Outros dispositivos podem acessar o Reino localmente, remotamente pela Internet ou, numa fase posterior, por uma rede formada por vários aparelhos próximos.

A arquitetura introduz quatro objetos fundamentais:

- **Reino:** unidade persistente de identidade, estado, conteúdo e políticas.
- **Nó:** aparelho que hospeda ou estende um Reino.
- **Território:** conjunto temporal de zonas de presença/alcance associado aos nós.
- **Experiência:** jogo ou atividade executada dentro de um Reino.

O princípio do produto é:

> **O usuário não possui apenas jogos; ele possui um mundo no qual os jogos vivem.**

A dimensão territorial acrescenta:

> **Um Reino pode possuir presença física por meio de uma rede de nós.**

---

## 2. Correções lógicas incorporadas

### 2.1 Reino não é sinônimo de jogo

Um erro conceitual inicial seria tratar o Reino como mais um jogo. A arquitetura separa explicitamente:

`Reino → áreas → experiências`.

Isso permite vários jogos coexistirem no mesmo espaço lógico.

### 2.2 Proximidade física não implica autorização

Estar perto de um nó apenas cria uma **evidência de presença**. O acesso continua subordinado a autorização, política e sessão.

`Acesso = identidade válida ∧ autorização válida ∧ política satisfeita ∧ transporte disponível`.

### 2.3 A rede física não deve começar como mesh proprietária

O MVP deve usar IP convencional sobre rede local para provar a arquitetura. Depois, acrescenta-se descoberta P2P e, por fim, multi-hop/mesh.

### 2.4 O estado do jogo precisa de uma autoridade

No P0, o Nó Soberano mantém o estado autoritativo. Nós secundários não fazem mutações concorrentes do estado oficial.

Isso reduz conflitos e torna o primeiro protótipo determinístico.

### 2.5 Criptografia própria não deve substituir protocolos maduros

O projeto terá identidade e autorização criptográficas próprias, mas não reinventará um canal seguro de transporte. O canal preferencial será QUIC com TLS 1.3. QUIC integra TLS, possui streams, controle de fluxo e suporte a migração de caminho; TLS 1.3 fornece autenticação e proteção contra escuta, adulteração e falsificação. Ver RFC 9000 e RFC 9846.

---

## 3. Requisitos fundamentais

### R1 — Persistência

O Reino DEVE sobreviver ao desligamento do aparelho.

### R2 — Soberania

O proprietário DEVE possuir uma identidade criptográfica que controle as políticas administrativas do Reino.

### R3 — Convite

O proprietário DEVE poder emitir permissões temporárias e limitadas.

### R4 — Multiplayer local

Dois jogadores DEVEM conseguir participar de uma mesma experiência usando rede local.

### R5 — Multiplayer remoto

A arquitetura DEVE permitir acesso remoto sem alterar o modelo lógico do Reino.

### R6 — Descoberta

Um dispositivo próximo PODE descobrir a existência de um Reino sem conhecer previamente o seu endereço IP.

### R7 — Território

Múltiplos nós DEVEM poder representar extensões de um mesmo Reino.

### R8 — Controle de acesso

A proximidade NÃO DEVE conceder acesso irrestrito.

### R9 — Isolamento

Uma experiência instalada NÃO DEVE receber acesso arbitrário a dados administrativos de outras experiências.

### R10 — Recuperação

Falhas de nó, rede ou processo NÃO DEVEM corromper o estado persistente do Reino.

---

## 4. Arquitetura de alto nível

```mermaid
flowchart TD
    U[Jogador] --> C[Realm Client]
    C --> RNP[RNP Stack]
    RNP --> T[Transport Layer]
    T --> H[Realm Host]
    H --> DB[(Realm State DB)]
    H --> STORE[Content Store]
    H --> POL[Policy / Capability Engine]
    H --> ID[Identity Service]
    H --> NODE[Node Manager]
    NODE --> N1[Node A]
    NODE --> N2[Node B]
    NODE --> N3[Node C]
```

Camadas:

1. **Realm Client** — interface e cliente da experiência.
2. **RNP Stack** — protocolo de aplicação.
3. **Transport Layer** — QUIC/TLS 1.3 preferencial.
4. **Realm Host** — autoridade do Reino.
5. **State DB** — metadados, estado persistente e journal.
6. **Content Store** — pacotes de experiências e assets.
7. **Policy Engine** — autorização baseada em capacidades.
8. **Identity Service** — chaves e identidades.
9. **Node Manager** — cadastro, saúde, sincronização e roteamento.

---

## 5. Estados do sistema

### 5.1 Estados de jogador/sessão

`ABSENT → DISCOVERED → INVITED → AUTHENTICATING → AUTHORIZED → ESTABLISHED → ACTIVE → DEGRADED → CLOSING → CLOSED`

Estados terminais adicionais:

`REJECTED`, `REVOKED`, `EXPIRED`.

### 5.2 Estados de nó

`PROVISIONING → PENDING_TRUST → ACTIVE → DEGRADED → DRAINING → OFFLINE`.

Estados administrativos:

`QUARANTINED`, `REVOKED`.

### 5.3 Invariantes

- Um nó `REVOKED` NÃO PODE voltar a `ACTIVE` sem novo provisionamento.
- Uma sessão `EXPIRED` NÃO PODE recuperar autorização por simples reconexão.
- Um visitante `AUTHORIZED` somente recebe scopes incluídos em sua capability.
- A saída de uma zona pode suspender uma experiência territorial sem revogar automaticamente a identidade.

---

## 6. Modelo matemático mínimo

Considere a rede de um Reino no instante `t`:

`G_R(t) = (V_R(t), E_R(t))`,

onde `V_R` são nós ativos e `E_R` são enlaces possíveis.

Cada nó `v` possui uma célula de cobertura lógica `C_v(t)`.

O território observado é:

`Z_R(t) = ⋃_{v ∈ V_R(t)} C_v(t)`.

Essa expressão é **topológica**, não uma promessa de precisão geométrica. O MVP considera presença por alcance de rede/rádio. Distância física confiável exige mecanismos posteriores de ranging.

Para um jogador `p` e recurso `x`, o predicado de autorização é:

`Allow(p,x,t) = I_identity ∧ I_capability(x) ∧ I_policy(x,t) ∧ I_presence(t) ∧ I_session(t)`.

No P0, `I_presence` significa conectividade local; no P1 pode incorporar descoberta por BLE; no P2 pode incorporar ranging autenticado.

---

## 7. Estado autoritativo

O Reino mantém um estado canônico `S_t`.

Cada mutação passa por:

`comando → validação → simulação → commit → journal → snapshot/hash`.

O hash canônico de estado é:

`H_t = Hash(CanonicalEncode(S_t))`.

Os nós secundários podem manter réplicas/caches, mas o P0 NÃO implementará consenso distribuído completo.

### 7.1 Razão

Consenso distribuído aumenta muito o espaço de falhas do primeiro produto. A primeira prova deve testar a experiência do usuário e a propriedade do Reino antes da descentralização plena.

---

## 8. Experiências

Cada experiência é um pacote assinado com:

- `experience_id`;
- `publisher_id`;
- `version`;
- `realm_api_version`;
- `entrypoint`;
- hashes de conteúdo;
- capacidades solicitadas;
- assinatura do pacote;
- limites de recursos.

Experiências devem executar isoladas do armazenamento administrativo do Reino.

P0: processos isolados + permissões explícitas.  
C1: sandbox reforçado com namespaces, seccomp/Landlock/bubblewrap ou mecanismo equivalente, conforme plataforma.

---

## 9. Loja e armazenamento

O armazenamento deve ser **content-addressed**.

Exemplo:

`chunk_hash = SHA-256(chunk)`

`package_root = MerkleRoot(chunks)`

O pacote é identificado pelo hash e pela assinatura do editor. Isso permite:

- deduplicação;
- verificação de integridade;
- distribuição por pares;
- cache em nós;
- restauração incremental.

O P0 pode usar filesystem + SQLite, sem distribuição P2P de conteúdo.

---

## 10. Estratégia de rede

### Perfil T0 — laboratório

Rede IP local convencional. Um roteador/AP pode ser usado como infraestrutura temporária.

### Perfil T1 — descoberta local

Beacon UDP e/ou descoberta P2P/BLE. Android possui APIs de Wi‑Fi Direct para descoberta e comunicação direta sem ponto de acesso intermediário; isso será tratado como um adaptador, não como dependência do RNP.

### Perfil T2 — remoto

QUIC/TLS 1.3 diretamente ou através de relay.

### Perfil T3 — territorial multi-hop

Overlay lógico sobre IP. Cada nó anuncia vizinhos e rotas.

---

## 11. Estratégia de desenvolvimento

### P0 — Prova do Reino

2 dispositivos.

Provar:

`criar Reino → criar experiência → convite → entrada → multiplayer → persistir → restaurar`.

### P1 — Prova territorial

3 nós reais.

Provar:

`descoberta → presença → entrada autorizada → passagem entre zonas → queda de nó → recuperação`.

### P2 — Prova distribuída

5–8 nós.

Provar:

`replicação → multi-hop → reeleição opcional de host → consistência → partição → recuperação`.

### C1 — Produto candidato

Hardware dedicado, secure boot, armazenamento protegido, SDK, loja e certificação.

---

## 12. Stack de referência

### Linguagens

- Rust: núcleo do Realm Host, RNP, identidade, storage e node daemon.
- Godot/C++/linguagem equivalente: cliente/experiência de jogo.
- TypeScript opcional: launcher/store UI.

### Persistência

- SQLite para catálogo, política e journal local.
- Filesystem/NVMe para pacotes e assets.
- Hash SHA-256 para identificação de conteúdo.

### Rede

- QUIC/TLS 1.3 para canal preferencial.
- UDP para discovery experimental.
- BLE para presença/discovery de baixo consumo.

### Criptografia

- Ed25519/EdDSA: assinatura de identidades e capabilities.
- X25519: quando houver ECDH adicional de aplicação.
- HKDF: derivação de chaves/contextos.
- ChaCha20-Poly1305: quando um canal AEAD próprio for realmente necessário; o MVP prioriza TLS.

As primitivas acima são padrões/documentadas pelo IETF; ver referências no README.

---

## 13. Requisitos do primeiro laboratório

> **Nota de continuidade (01/10/2026):** a lista de laboratório foi sucedida pela referência R1 de `16_HARDWARE_PLATAFORMA_R1_v1.0.md`, seção 52 (REINO CORE + PC de desenvolvimento + Edge Node + LoRa Beacon + switch 2.5 GbE + roteador + controle + instrumentos), conforme `ADENDO_HARDWARE_CONTINUIDADE.md`. A lista abaixo permanece para o perfil P0 em CM5.

- 2 computadores ou CM5;
- 2 controladores;
- 1 roteador Wi‑Fi;
- 1 monitor/TV;
- 1 switch opcional;
- cabos Ethernet;
- software de captura de logs;
- repositório Git.

### Critério de sucesso do laboratório

Um jogador A cria um Reino, instala a experiência `Arena-01`, emite um convite para B, B entra, ambos jogam uma partida, o estado final é salvo, o host é reiniciado e o Reino reaparece sem perda do estado.

---

## 14. Decisões deliberadamente adiadas

- realidade aumentada/VR;
- blockchain/tokenização;
- moeda interna;
- consenso distribuído completo;
- geolocalização precisa;
- UWB obrigatório;
- hardware proprietário definitivo;
- marketplace mundial;
- streaming de jogos por nuvem;
- rede mesh global.

Esses elementos só entram após validação do núcleo.

---

## 15. Métricas de primeira ordem

### Rede

- latência mediana;
- p95/p99 de latência;
- jitter;
- perda de pacotes;
- tempo de descoberta;
- tempo de handshake;
- tempo de reconexão.

### Sistema

- tempo de boot;
- tempo de restauração do Reino;
- uso de RAM;
- CPU por número de jogadores;
- I/O de armazenamento.

### Produto

- passos necessários para convidar;
- taxa de falhas de entrada;
- tempo para começar a partida;
- comportamento quando a rede cai;
- compreensão da noção de Reino pelo usuário.

---

## 16. Hipóteses a validar

H1. Usuários entendem Reino como conceito distinto de jogo.

H2. Um mundo persistente melhora a sensação de propriedade e continuidade.

H3. Presença física acrescenta uma mecânica de jogo útil sem precisar de geolocalização precisa.

H4. Pequenos nós distribuídos podem ampliar a presença territorial sem precisar de infraestrutura central pesada.

H5. O proprietário aceita conceder capacidades específicas em vez de acesso binário ao Reino inteiro.

---

## 17. Perguntas de pesquisa abertas

1. Como provar presença física com segurança suficiente sem exigir GPS?
2. Qual topologia produz menor latência por watt?
3. Quando a replicação deixa de compensar frente à autoridade central do Reino?
4. Como evitar trapaça em experiências distribuídas?
5. Como executar conteúdo de terceiros sem comprometer o Reino?
6. Qual experiência inicial melhor comunica o conceito?
7. Em que ponto um nó deve virar mero relay, servidor de zona ou executor de simulação?

---

## 18. Critério de passagem para C1

O projeto só deve avançar para produto físico quando:

- P0 passa todos os testes críticos;
- P1 demonstra território com ≥3 nós;
- não há corrupção de estado em testes de falha;
- capabilities são verificadas criptograficamente;
- experiências não escapam do sandbox definido;
- descoberta e autorização apresentam UX compreensível;
- os custos de hardware são compatíveis com o mercado-alvo.

---

## 19. Referências técnicas

Ver `README.md`. Tecnologias de rede e criptografia devem ser implementadas a partir das especificações oficiais correspondentes, não de versões informais encontradas em tutoriais.

---

# ADENDO v1.1 — Estratégia Comercial + LoRa

**Data do adendo:** 01/10/2026

## A. Direção comercial

O projeto passa a ter como parceiro-alvo prioritário a **empresa-alvo**, mas não deve ser apresentado como uma simples ideia de console.

A unidade comercial a ser oferecida é:

> **arquitetura de plataforma + protocolo + protótipo + know-how + eventual PI técnica + modelo territorial.**

Modelo comercial preferencial:

```text
PoC pago
   ↓
option / term sheet
   ↓
licença estratégica
   ↓
royalties + mínimos
```

Alternativas:

```text
JDA / desenvolvimento conjunto
ou
Aquisição de IP/empresa
ou
Investimento estratégico em startup
```

## B. Público interno prioritário da empresa-alvo

A primeira audiência deve ser formada por funções ligadas a:

- linha de hardware da plataforma;
- SO da plataforma;
- networking/multiplayer;
- arquitetura de sistemas distribuídos;
- ecossistema de desenvolvedores da plataforma.

Não apresentar inicialmente ao responsável por um jogo específico.

## C. LoRa incorporado à arquitetura

A arquitetura passa a distinguir explicitamente:

**LoRa = camada física/modulação de baixa taxa**

**LoRaWAN = protocolo LPWAN normalmente organizado em star-of-stars**

**RNP-LR-P2P = perfil experimental do REINO para comunicação direta de pequenos eventos via LoRa**

**RNP-LW = perfil do REINO sobre infraestrutura LoRaWAN**

O gameplay permanece no plano IP de alta capacidade.

## D. Regra de engenharia

```text
LoRa / LoRaWAN
      ↓
descoberta + presença + controle territorial
      ↓
RNP
      ↓
Wi‑Fi / Ethernet / Internet / QUIC
      ↓
gameplay
```

## E. Critério de sucesso comercial inicial

A abordagem é considerada bem-sucedida quando produz:

1. reunião com responsável técnico/produto adequado;
2. interesse em avaliar o protótipo;
3. autorização para diligência técnica;
4. negociação de PoC ou instrumento equivalente.

A primeira meta não é fechar venda imediata.

## F. Documentação adicional

Consultar:

- `08_ESTRATEGIA_LICENCIAMENTO_ROYALTIES_v1.0.md`
- `09_RNP_LORA_PROFILE_v0.1.md`
- `10_DOSSIE_EXECUTIVO_v1.0.md`
- `11_PI_E_PROTECAO_NEGOCIACAO_v1.0.md`
- `12_PITCH_20_MINUTOS.md`
- `13_PLANO_MVP_IMPLEMENTACAO_v1.1.md`
- `14_TERM_SHEET_MODELO.md`
- `15_BRIEF_NAO_CONFIDENCIAL.md`
