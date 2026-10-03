# REINO DIGITAL — Organização do Trabalho: Feitos e A Fazer

**Versão:** 1.1
**Data:** 01/10/2026
**Status:** CONTROLE DE TRABALHO
**Objetivo:** consolidar o que já foi produzido, listar o que falta e preparar a entrega da documentação de apresentação à empresa-alvo (ou outra empresa).

---

## 1. Situação geral

| Item | Estado |
|---|---|
| Fase atual | Especificação v1.0 + pacote comercial (adendo v1.1) + especificação de hardware R1 |
| Documentos produzidos | 21 + README |
| Eixo técnico | ✅ Concluído (arquitetura, RNP, segurança, malha, hardware, roadmap, dados) |
| Eixo hardware (R1) | ✅ Especificação profunda `16_HARDWARE_PLATAFORMA_R1` (REINO CORE, Core→Edge→Beacon) + adendo |
| Eixo comercial | ✅ Estratégia, dossiê, pitch, term sheet e brief escritos |
| Eixo LoRa | ✅ Perfil RNP-LoRa especificado e adendos incorporados |
| Código implementado | ⚠ P0 UE 5.8 recebido (`20_UNREAL_P0/`, *source-complete*) — compilação e runbook pendentes; marcos oficiais M0–M6 ainda não iniciados |
| Protótipo físico | ❌ Nenhum (BOM do R1 definida, compra pendente) |
| Material visual (slides/diagramas) | ✅ Deck de 10 slides com diagramas; ⏳ pendem mockups de tela e vídeo |
| Checklist de PI | ✅ Executado (doc 18) — pendem ações humanas (especialista, marca) |
| Repositório | ✅ `REINO_DIGITAL` (**privado**, completo) + `REINO_DIGITAL_BRIEF` (**público**, pacote não confidencial: 10/12/15 + deck) |
| Canal de acesso à empresa-alvo | ❌ Não definido (o doc 08 exige introdução profissional) |

**Resumo:** o pensamento — técnico, de hardware e comercial — está feito, e o material de primeira entrega (brief, dossiê, deck, checklist de PI) está pronto. O que falta é **definir o canal de acesso à empresa-alvo**, **provar com código** (M0–M6) e **montar o laboratório R1**.

---

## 2. FEITO — Inventário de entregas

### 2.1 Documentos concluídos

#### Eixo técnico

| # | Documento | O que ele entrega | Situação |
|---|---|---|---|
| 00 | `00_CONTINUIDADE_MESTRA.md` | Visão, decisões, R1–R10, arquitetura, modelo matemático, P0–C1 + **adendo v1.1 (Estratégia Comercial + LoRa)** | ✅ Concluído |
| 01 | `01_ESPECIFICACAO_TECNICA_v1.0.md` | Componentes C01–C11, ciclo de vida, autoridade, comando/snapshot, falhas, API lógica | ✅ Concluído |
| 02 | `02_RNP_v0.1_PROTOCOLO.md` | Realm Network Protocol: envelope, 24 mensagens, handshake, anti-replay, erros | ✅ Concluído |
| 03 | `03_CRIPTOGRAFIA_SEGURANCA_v1.0.md` | Hierarquia de identidades, capabilities, revogação, modelo de ameaças (A–E) | ✅ Concluído |
| 04 | `04_MALHA_TERRITORIAL_v1.0.md` | Papéis de nó, descoberta D0–D2, zonas, métrica de rota, experimento P1 | ✅ Concluído |
| 05 | `05_HARDWARE_MVP_v1.0.md` | BOM do nó (CM5 8 GB), SO, appliance, térmica/energia + **seção 11: interface LoRa** — com nota apontando ao doc 16 | ✅ Concluído |
| 06 | `06_ROADMAP_TESTES_v1.0.md` | 11 sprints, testes T01–T10, metas de desempenho, critérios de pronto P0/P1 | ✅ Concluído |
| 07 | `07_MODELOS_DE_DADOS_E_APIS.md` | Manifestos, Capability API, tabelas SQLite, auditoria | ✅ Concluído |
| 09 | `09_RNP_LORA_PROFILE_v0.1.md` | Correção LoRa × LoRaWAN, perfis RNP-LW e RNP-LR-P2P, beacon, privacidade, regulatório BR | ✅ Concluído |
| 16 | `16_HARDWARE_PLATAFORMA_R1_v1.0.md` | **Referência de engenharia do aparelho físico:** REINO CORE, R1 x86-64 (Ryzen 7 8700G, 32 GB DDR5, NVMe duplo, TPM 2.0, 2.5 GbE, Wi-Fi 6E, LoRa), família Core→Edge→Beacon, 59 seções | ✅ Concluído |
| — | `ADENDO_HARDWARE_CONTINUIDADE.md` | Decisões consolidadas de hardware + experimento prioritário (presença → gameplay) | ✅ Concluído |

#### Eixo comercial

| # | Documento | O que ele entrega | Situação |
|---|---|---|---|
| 08 | `08_ESTRATEGIA_LICENCIAMENTO_ROYALTIES_v1.0.md` | Por que a empresa-alvo, audiência-alvo, pedidos A–D, royalties, o que **não** pedir, sequência negocial | ✅ Concluído |
| 10 | `10_DOSSIE_EXECUTIVO_v1.0.md` | Dossiê não confidencial: pitch de 30 s, problema, solução, cenas de demonstração, pedido | ✅ Concluído |
| 11 | `11_PI_E_PROTECAO_NEGOCIACAO_v1.0.md` | Ativos a proteger, classes público/restrito/confidencial, checklist pré-contato, cláusulas de risco | ✅ Concluído |
| 12 | `12_PITCH_20_MINUTOS.md` | Roteiro de 20 slides para a apresentação | ✅ Concluído |
| 13 | `13_PLANO_MVP_IMPLEMENTACAO_v1.1.md` | Stack P0 (Rust/SQLite/QUIC), estrutura de repositório, marcos M0–M6, critério de sucesso do MVP | ✅ Concluído |
| 14 | `14_TERM_SHEET_MODELO.md` | Modelo de term sheet: objeto, exclusividade, PoC, royalty, auditoria, aquisição/investimento | ✅ Concluído |
| 15 | `15_BRIEF_NAO_CONFIDENCIAL.md` | Texto-base de primeira contato (2 páginas), sem detalhes sensíveis | ✅ Concluído |
| — | `README.md` | Índice completo, ordem de leitura, decisões novas (Estratégia Comercial + LoRa) | ✅ Concluído |

#### Documentos de controle e entrega

| # | Documento | O que ele entrega | Situação |
|---|---|---|---|
| 17 | `17_ORGANIZACAO_FEITOS_E_PENDENCIAS.md` | Controle de trabalho: feitos, pendências e plano até a apresentação | ✅ Concluído |
| 18 | `18_PI_CHECKLIST_EVIDENCIAS_v1.0.md` | Checklist de PI executado: hashes SHA-256, backup, repositório, busca preliminar de anterioridade | ✅ Concluído |
| 19 | `19_DIARIO_DE_DESENVOLVIMENTO.md` | Diário de desenvolvimento (evidência de autoria e datas) | ✅ Concluído |
| — | `deck de apresentação` | Deck de primeiro contato: 10 slides 16:9 com diagramas renderizados (docs 08/10/12/15) | ✅ Concluído |

> **Nota de numeração:** o doc 16 é o de hardware (referência externa incorporada pelo adendo); os documentos de controle ocupam 17–19 desde a integração de 01/10/2026.

### 2.2 Conquistas de engenharia (já resolvidas)

- [x] Conceito de produto: **Reino ≠ jogo**; `Reino → áreas → experiências`
- [x] Princípio de propriedade: o usuário possui um mundo persistente
- [x] 10 requisitos fundamentais (R1–R10) escritos e testáveis
- [x] Arquitetura de 9 camadas com estado autoritativo (`comando → validação → simulação → commit → journal → hash`)
- [x] Modelo de estados de sessão e nó com invariantes
- [x] Protocolo próprio **RNP v0.1** (handshake, anti-replay, 24 mensagens, códigos de erro)
- [x] Decisão de segurança: identidade própria + transporte maduro (QUIC/TLS 1.3)
- [x] Modelo de ameaças com 5 atacantes e mitigações
- [x] Sistema de capabilities: escopo mínimo, TTL, revogação em 3 níveis
- [x] Malha territorial com papéis de nó e métrica de custo de rota
- [x] Hardware de referência (CM5 8 GB) com BOM e critérios de adequação
- [x] Roadmap de 11 sprints + 10 testes críticos + metas de desempenho
- [x] Modelos de dados (5 manifestos) e 9 tabelas SQLite
- [x] Auditoria com 9 eventos administrativos
- [x] **Especificação profunda de hardware R1** (doc 16, 59 seções): REINO CORE x86-64 (Ryzen 7 8700G, 32 GB DDR5, NVMe duplo separando sistema × Reino, TPM 2.0, 2.5 GbE, Wi-Fi 6E, LoRa, Mini-ITX)
- [x] **Família de nós** `Core → Edge → Beacon` e evolução `R0 → R1 → R1-E → C1 → C2`
- [x] **Identidades desacopladas:** `Device_ID ≠ Realm_ID ≠ Owner_ID ≠ Player_ID` + migração/backup do Reino entre aparelhos
- [x] **Modelo de persistência** log + checkpoint (journal → snapshot) com WAL e recuperação
- [x] **Plano lógico de comunicações** G/C/P/B/D e canal duplo (presença LoRa + gameplay banda larga)
- [x] **Modo simulador** de múltiplos nós virtuais (`SIM_MODE`) num único R1
- [x] **16 critérios de aceitação do hardware R1** e 8 questões em aberto (Q1–Q8)
- [x] **Protótipo P0 Unreal Engine 5.8** (`20_UNREAL_P0/`, 34 arquivos): Realm persistente acima do jogo, owner/visitor com capabilities escopadas, replicação autoritativa, snapshot `USaveGame`, journal append-only, scripts host/client e testes do núcleo independente com PASS

### 2.3 Conquistas comerciais/estratégicas (já resolvidas — novas)

- [x] **Tese comercial definida:** `PoC pago → licença estratégica → royalties` (com JDA/aquisição/investimento como alternativas)
- [x] **Documento de estratégia comercial** com audiência-alvo, 4 formatos de pedido e limites do que não pedir
- [x] **Posicionamento:** vender conjunto `arquitetura + protocolo + protótipo + docs + know-how + PI`, não "uma ideia"
- [x] **Dossiê executivo não confidencial** de 13 seções com pitch de 30 segundos
- [x] **Brief de primeira contato** que não revela segredos de implementação
- [x] **Roteiro de pitch de 20 slides** com pedido claro ao final
- [x] **Modelo de term sheet** cobrindo licença, PoC, aquisição e investimento
- [x] **Estratégia de PI:** classes de divulgação, checklist pré-contato, cuidados com IP preexistente vs. criado
- [x] **Avaliação honesta do canal:** a empresa-alvo não tem canal de "envie sua ideia" → exige introdução profissional
- [x] **Nova decisão arquitetural LoRa:** LoRa = plano de controle/presença; gameplay = plano IP (corrige erro comum LoRa = LoRaWAN mesh)
- [x] **Plano de MVP v1.1** com marcos M0–M6 até uma demonstração apresentável
- [x] **Critério de sucesso do MVP:** Reino persistente + jogador autorizado + nó físico alterando estado territorial sem transportar o gameplay
- [x] **Observações jurídicas** incluídas nos docs 08, 11 e 14 (não é oferta vinculante; consultar advogado)

---

## 3. A FAZER

### 3.1 🔴 Prioridade imediata — Empacotar a apresentação para entrega

> Os textos existem; falta o material de entrega e a revisão final.

**A. Definição estratégica (desbloqueia todo o resto)**

- [ ] Definir **como acessar a empresa-alvo**: mapear introduções possíveis (advogado de PI, investidor, aceleradora, publisher, contato no ecossistema) — ver seção 8 do doc 08
- [x] Definir formato da primeira abordagem: **brief (2 págs) + até 10 slides** (seção 7 do doc 08) — brief = doc 15; deck = `deck de apresentação`
- [ ] Definir prazo e responsável por cada passo

**B. Artefatos visuais**

- [x] **Deck de 10 slides** para primeiro contato (`deck de apresentação`, 16:9, gerado a partir dos docs 08/10/12/15)
- [x] **Diagramas renderizados** dentro do deck (formas nativas, editáveis no PowerPoint):
  - [x] Hierarquia Reino → jogos / amigos / território (slide 3)
  - [x] Arquitetura simplificada: Cliente → RNP → QUIC/TLS → Host → Estado (slide 4)
  - [x] Três planos de rede: dados × controle LoRa × sessão segura (slide 5)
  - [x] Topologia territorial: Reino + nós + zona (slide 6)
  - [x] Fluxo PoC → licença → royalties (slide 10)
  - [ ] Handshake RNP (doc 02, seção 6) — omitido do deck não confidencial (detalhe técnico da classe "restrito")
  - [ ] Cenas de demonstração do dossiê (doc 10, seção 5) — depende do protótipo
- [ ] Mockups das cenas do dossiê ("MEU REINO" na tela, detecção do Reino, etc.)
- [ ] (Ideal) **vídeo curto ou protótipo clicável** da demonstração M6

**C. Revisão e consistência do pacote**

- [ ] Conferir se o adendo v1.1 do doc 00 está refletido em todos os documentos afetados
- [ ] Revisar que nenhum documento da classe "não confidencial" (10, 12, 15) vaza detalhes da classe "restrito/confidencial" (doc 11)
- [ ] Revisão ortográfica e de datas de todo o pacote (21 documentos + README)
- [x] Gerar versão congelada com hash (checklist do doc 11, seção 4) — manifesto SHA-256 no doc 18

**D. Checklist pré-primeiro-contato (doc 11, seção 4)**

- [x] Nome e identidade do projeto formalizados — `REINO DIGITAL` / `RNP` (docs 00 e README)
- [x] Autor/contribuidores documentados — doc 18, seção 3 (Euzébio Soares dos Santos — euambiente@gmail.com)
- [x] Repositório criado — Git local + repositório remoto `github.com/ebiossanto/REINO_DIGITAL` (privado; público em 02/10/2026 por breve período, revertido no mesmo dia)
- [x] Versão congelada da documentação + cópia de segurança — doc 18 + backup ZIP
- [x] Hash dos documentos críticos — doc 18, seção 5
- [x] Diário de desenvolvimento iniciado — doc 19
- [x] Busca preliminar de anterioridade — doc 18, seção 6
- [ ] Consulta com especialista em PI — **ação humana pendente**
- [ ] Vídeo do protótipo — depende do marco M6

### 3.2 🟠 Prioridade média — Conteúdo de negócio que ainda falta

> Os docs cobrem estratégia comercial, mas estes pontos continuam ausentes:

- [ ] **Análise competitiva** (Minecraft Realms, streaming de jogo em rede, servidores caseiros, Roblox, nuvem) — o doc 11 admite que "nunca fez nada parecido" é uma afirmação frágil
- [ ] **Proposta de valor em uma frase** pronta para o brief
- [ ] **Equipe/atuação**: quem executa, lacunas (importante para JDA/aquisição)
- [ ] **Estimativa de custo do PoC** (hardware + tempo de desenvolvimento) — necessário para o Pedido A
- [ ] Verificação de marca/nome (REINO DIGITAL) antes do contato

### 3.3 🟡 Prioridade média — Melhorias na documentação existente

- [ ] Padronizar cabeçalhos (Versão/Data/Status) — docs 01, 03, 04, 06, 07 ainda sem eles
- [ ] Extrair testes T01–T10 e métricas (docs 06 e 13) para checklist executável
- [ ] Revisar validade das referências externas antes da entrega final

### 3.4 🟢 Prioridade posterior — Implementação (não bloqueia a apresentação, mas sustenta o pitch)

- [ ] **P0 UE 5.8 — verificação local (imediato):** instalar a engine, compilar o módulo de `20_UNREAL_P0/`, executar o runbook completo (`P0_DEMO_RUNBOOK.md`: 2 clientes, convite, mutação, save/restart, journal) e registrar as evidências exigidas pelo pacote (versão UE, OS, hardware, config de build, resultado, hash do vídeo) — tag `P0-UE5.8-verified-YYYYMMDD` só após sucesso

Sequência nos docs `06` e `13` (Sprints 0–4 / M0–M6):

- [ ] **M0 — Reino local:** RealmID, chave do proprietário, manifest, restauração após desligamento
- [ ] **M1 — Convite:** capability com assinatura, expiração, revogação
- [ ] **M2 — Multiplayer:** 2 jogadores, sessão segura, estado autoritativo
- [ ] **M3 — Descoberta local:** encontrar nó, metadados mínimos, autenticar antes de autorizar
- [ ] **M4 — LoRa:** beacon territorial, recepção por outro nó, evento de presença, zero gameplay pelo LoRa
- [ ] **M5 — Nó territorial:** terceiro aparelho, ZoneID, entrada/saída de zona, fallback IP
- [ ] **M6 — Demonstração:** fluxo completo `ligar → Reino → detectar → autorizar → jogar → nó LoRa → zona`
- [ ] Comprar/montar o laboratório conforme `16_HARDWARE_PLATAFORMA_R1`, seção 52: 1× REINO CORE R1, 1× PC de desenvolvimento, 1× Edge Node (CM5), 1× LoRa Beacon, switch 2.5 GbE, roteador Wi‑Fi, controle Bluetooth, instrumentos de medição — orçar e comparar com a lista antiga (doc 00, seção 13)
- [ ] Verificar requisitos regulatórios de RF para o Brasil (doc 09, seção 7)
- [ ] Testes de interoperabilidade e revisão criptográfica do RNP (doc 02, seção 19)

---

## 5. Plano de execução sugerido

| Etapa | Entrega | Depende de |
|---|---|---|
| 1 | Escolher o canal de acesso à empresa-alvo e o formato do primeiro contato | Decisão do responsável |
| 2 | Checklist PI + repositório + versão congelada com hash (doc 11) | — (rodar em paralelo) |
| 3 | Deck de 10 slides + diagramas renderizados + mockups | Textos prontos (docs 10/12/15) ✅ |
| 4 | Revisão de confidencialidade e revisão ortográfica do pacote | Etapa 3 |
| 5 | Estimativa de custo e cronograma do PoC (para o Pedido A) | Doc 13 (M0–M6) ✅ |
| 6 | Primeiro contato via introdução profissional + brief (doc 15) | Etapas 1–4 |
| 7 | Iniciar M0 em paralelo (credibilidade + material de demonstração) | Repositório no GitHub |

**Estimativa:** etapas 1–4 podem ser concluídas sem código. A etapa 7 fortalece muito a reunião de avaliação.

---

## 6. Critério de pronto para apresentar

- [ ] Canal de acesso definido e introdução combinada
- [ ] Brief de 2 páginas + deck de ≤10 slides finais
- [ ] Todos os diagramas visíveis sem renderizador Mermaid
- [ ] Nenhum detalhe "restrito/confidencial" em material da classe "público" (doc 11)
- [ ] Checklist PI do doc 11 integralmente marcado
- [ ] Versão congelada dos documentos com hash registrado
- [ ] Estágio real comunicado com precisão ("especificação + estratégia prontas; protótipo em início")
- [ ] Pedido único e claro: **avaliação técnica financiada (PoC)**
- [ ] Nenhum claim de segurança exagerado (doc 03, seção 16)
- [ ] Pacote revisado: ortografia, datas e índices

---

*Nota: o objetivo mínimo da primeira conversa (seção 11 do doc 08) não é dinheiro — é que a empresa-alvo aceite uma segunda conversa técnica com as pessoas certas.*
