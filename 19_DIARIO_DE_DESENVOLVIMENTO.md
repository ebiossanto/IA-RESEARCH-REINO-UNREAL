# REINO DIGITAL — Diário de Desenvolvimento

**Propósito:** registrar datas e fatos de desenvolvimento como evidência de autoria e anterioridade (item do checklist do doc `11_PI_E_PROTECAO_NEGOCIACAO_v1.0.md`, seção 4).

**Formato:** entradas em ordem cronológica, mais recente no final. Cada entrada registra: data, o que foi feito, entregáveis e observações.

---

## 2026-10-01 — Sessão 1: criação do pacote de continuidade v1.0

**Contexto:** formalização inicial da ideia para torná-la suficientemente específica para iniciar implementação.

**Entregáveis:**

- `README.md` — índice e princípios do pacote;
- `00_CONTINUIDADE_MESTRA.md` — visão, requisitos R1–R10, arquitetura, modelo matemático, estratégia P0–C1;
- `01_ESPECIFICACAO_TECNICA_v1.0.md` — componentes C01–C11, ciclo de vida, regras de autoridade, falhas;
- `02_RNP_v0.1_PROTOCOLO.md` — Realm Network Protocol v0.1;
- `03_CRIPTOGRAFIA_SEGURANCA_v1.0.md` — identidade, capabilities, modelo de ameaças;
- `04_MALHA_TERRITORIAL_v1.0.md` — nós, zonas, descoberta, roteamento;
- `05_HARDWARE_MVP_v1.0.md` — BOM (CM5), SO, requisitos;
- `06_ROADMAP_TESTES_v1.0.md` — 11 sprints, testes T01–T10;
- `07_MODELOS_DE_DADOS_E_APIS.md` — manifestos, APIs, tabelas.

**Observações:** status declarado como DRAFT DE ENGENHARIA; arquitetura congelada para P0.

---

## 2026-10-01 — Sessão 2: adendo v1.1 (Estratégia Comercial + LoRa)

**Contexto:** definição da direção comercial (a empresa-alvo como parceiro-alvo prioritário) e da nova decisão arquitetural de rádio de baixa taxa.

**Entregáveis:**

- `08_ESTRATEGIA_LICENCIAMENTO_ROYALTIES_v1.0.md` — estratégia comercial, pedidos A–D, royalties;
- `09_RNP_LORA_PROFILE_v0.1.md` — perfis RNP-LW e RNP-LR-P2P, correção LoRa × LoRaWAN;
- `10_DOSSIE_EXECUTIVO_v1.0.md` — dossiê não confidencial;
- `11_PI_E_PROTECAO_NEGOCIACAO_v1.0.md` — PI, classes de divulgação, checklist;
- `12_PITCH_20_MINUTOS.md` — roteiro de 20 slides;
- `13_PLANO_MVP_IMPLEMENTACAO_v1.1.md` — marcos M0–M6;
- `14_TERM_SHEET_MODELO.md` — modelo de term sheet;
- `15_BRIEF_NAO_CONFIDENCIAL.md` — brief de primeira contato;
- Adendos incorporados aos docs `00` (seção adendo v1.1), `05` (seção 11 — interface LoRa) e `02` (referência TLS/QUIC).

**Observações:** tese comercial fixada como `PoC pago → licença estratégica → royalties`.

---

## 2026-10-01 — Sessão 3: organização do trabalho e mesclagem

**Contexto:** necessidade de controlar o que já foi feito e o que falta para a apresentação.

**Entregáveis:**

- `17_ORGANIZACAO_FEITOS_E_PENDENCIAS.md` — inventário de entregas e plano até a apresentação;
- Mesclagem do pacote `REINO_DIGITAL_v1.0_DOCUMENTOS (1).zip` (docs 08–15 + adendos) sem perda de conteúdo;
- Atualização do índice em `README.md`.

---

## 2026-10-01 — Sessão 4: execução do checklist de PI e material de apresentação

**Contexto:** execução prática do checklist da seção 4 do doc 11 e produção dos artefatos visuais para o primeiro contato.

**Entregáveis:**

- `18_PI_CHECKLIST_EVIDENCIAS_v1.0.md` — checklist executado com evidências;
- `19_DIARIO_DE_DESENVOLVIMENTO.md` — este diário;
- Manifesto de SHA-256 dos documentos congelados (registrado no doc 18);
- Repositório Git local com commits datados;
- Cópia de segurança do pacote;
- `deck de apresentação` — deck de 10 slides com diagramas, para primeiro contato.

**Observações:** itens dependentes de ação humana (vídeo de protótipo, busca de anterioridade profissional, consulta a especialista em PI, registro de marca) permanecem abertos e estão listados no doc 18.

---

## 2026-10-01 — Sessão 5: adendo de hardware e consolidação na pasta REINO

**Contexto:** recebimento de `ADENDO_HARDWARE_CONTINUIDADE.md` e do pacote `REINO_DIGITAL_v1.0_HARDWARE_ATUALIZADO.zip`.

**Entregáveis:**

- incorporação do `16_HARDWARE_PLATAFORMA_R1_v1.0.md` (59 seções) como referência de engenharia do aparelho físico (REINO CORE, R1 x86-64, família Core → Edge → Beacon);
- incorporação do `ADENDO_HARDWARE_CONTINUIDADE.md`;
- renumeração dos documentos de controle: `16_ORGANIZACAO` → `17_ORGANIZACAO`, `17_PI_CHECKLIST` → `18_PI_CHECKLIST`, `18_DIARIO` → `19_DIARIO` (liberando o nº 16 para o hardware), com atualização de todas as referências cruzadas;
- notas de continuidade nos docs `00` (laboratório), `05` (hardware MVP → Edge Node) e `13` (plano MVP → R1);
- README, doc `17_ORGANIZACAO` e deck de 10 slides atualizados;
- manifesto de hashes recalculado no doc `18_PI_CHECKLIST`;
- novo commit Git com tag `v1.1-hardware`;
- consolidação de todos os documentos na pasta `REINO` da Área de Trabalho.

**Observações:** o experimento prioritário passa a ser `PRESENÇA → DESCOBERTA → AUTORIZAÇÃO → CANAL RÁPIDO → GAMEPLAY` (adendo, seção final).

---

## 2026-10-01 — Sessão 6: identidade do autor e repositório no GitHub

**Contexto:** confirmação dos dados do autor e publicação do pacote em repositório remoto privado.

**Entregáveis:**

- identidade registrada nos documentos: **Euzébio Soares dos Santos** (euambiente@gmail.com, GitHub `ebiossanto`);
- configuração de `user.name`/`user.email` no repositório Git local;
- repositório privado criado: **https://github.com/ebiossanto/REINO_DIGITAL**;
- checklist de PI do doc 18 atualizado (item "repositório privado" concluído);
- manifesto SHA-256 recalculado e novo commit enviado ao repositório remoto.

**Observações:** permanecem pendentes os itens de ação humana do doc 18, seção 8 (especialista de PI, busca profissional de anterioridade, registro de marca, licença do repositório, vídeo do protótipo).

---

## 2026-10-02 — Sessão 7: repositório tornado público

**Contexto:** decisão do autor de alterar a visibilidade do repositório de privada para pública.

**Entregáveis:**

- visibilidade alterada via GitHub CLI (`gh repo edit --visibility public`); repositório confirmado como **PUBLIC**: https://github.com/ebiossanto/REINO_DIGITAL;
- referências de visibilidade atualizadas em `README.md`, `17_ORGANIZACAO` e `18_PI_CHECKLIST`;
- item do checklist de PI marcado como **⚠️ com desvio** (doc 11 pede repositório privado — decisão contrária tomada pelo autor em 02/10/2026);
- manifesto SHA-256 recalculado, commit enviado ao repositório remoto.

**Observações:** com a visibilidade pública, todo o conteúdo dos documentos passa a ser acessível sem autenticação — inclusive o conteúdo classificado como **restrito** no doc 11, seção 3 (handshake RNP nos docs 02 e 09). Foi registrada pendência de revisão no doc 18, seção 8. Alternativas, se necessário: mover os docs restritos para repositório privado separado ou retornar à visibilidade privada.

---

## 2026-10-02 — Sessão 8: repositório retornando à visibilidade privada

**Contexto:** decisão do autor de reverter a publicação do repositório, no mesmo dia.

**Entregáveis:**

- visibilidade alterada de pública para privada via GitHub CLI (`gh repo edit --visibility private`); confirmado `visibility: PRIVATE`;
- referências de visibilidade atualizadas em `README.md`, `17_ORGANIZACAO` e `18_PI_CHECKLIST`;
- item do checklist de PI restaurado para ✅ (doc 11 atendido: repositório privado);
- pendência "revisar conteúdo restrito" encerrada — docs 02/09 (handshake RNP) protegidos novamente;
- manifesto SHA-256 recalculado, commit enviado ao repositório remoto.

**Observações:** histórico de visibilidade registrado: **privado** (01/10) → **público** (02/10) → **privado** (02/10). A breve exposição pública foi revertida no mesmo dia e não gerou conteúdo sensível além dos documentos já versionados.

---

## 2026-10-02 — Sessão 9: repositório público só com o pacote não confidencial

**Contexto:** o convite ao contato da empresa-alvo exigia um link acessível sem login, mas o repositório completo é privado e contém material das classes restrito/confidencial. Solução: separar o pacote da classe "não confidencial" (doc 11, seção 3) num repositório público.

**Entregáveis:**

- nova pasta `REINO_DIGITAL_BRIEF/` dentro de `REINO/` (ignorada pelo Git do repositório principal via `.gitignore`);
- pacote montado conforme doc 18, seção 4 — materiais da classe PÚBLICA: `15_BRIEF`, `10_DOSSIE`, `12_PITCH` e `deck de apresentação`;
- `README.md` dedicado ao pacote (classificação, conteúdo, escopo e contato);
- repositório público criado e publicado: **https://github.com/ebiossanto/REINO_DIGITAL_BRIEF**;
- registro no `README.md` principal e na situação geral do doc 17.

**Observações:** o repositório principal permanece **privado**. Este é o link compartilhável para primeiro contato, sem exigir conta no GitHub nem convite.

---

## 2026-10-03 — Sessão 10: protótipo P0 (Unreal Engine 5.8) integrado

**Contexto:** recebimento de `ReinoDigitalP0_Unreal5.8_P0.zip` — primeira camada de código executável do REINO.

**Entregáveis:**

- extração e integração em `20_UNREAL_P0/` seguindo a estrutura recomendada de `20_UNREAL_P0/Docs/INTEGRATE_INTO_REINO_DIGITAL.md`;
- 34 arquivos: código C++ (Realm persistente, owner/visitor, capabilities escopadas, replicação autoritativa, `USaveGame`, journal), `Config/`, `Scripts/` host+client, `Tests/` do núcleo e 6 documentos de engenharia (release status, quickstart, runbook, prova, arquitetura, integração);
- `README.md`, doc `17_ORGANIZACAO` (situação, feitos e pendências) e `.gitignore` (artefatos UE: Binaries/Intermediate/Saved/DDC) atualizados;
- manifesto SHA-256 recalculado; commit enviado ao repositório privado.

**Observações:** regra de status do próprio pacote — ***source-complete P0 ≠ UE-runtime-verified P0***: o módulo **nunca foi compilado** na engine (o ambiente de preparação não tinha UE). Os testes do núcleo independente constam como PASS (`REINO DIGITAL P0 core tests: PASS`). Próximo passo: instalação local da UE 5.8 (Epic Games Launcher — exige privilégios de administrador) e execução do runbook; a tag `P0-UE5.8-verified-YYYYMMDD` só pode ser criada após sucesso em máquina limpa.

---

*Próxima entrada: instalação da UE 5.8, compilação do P0 e execução do runbook (2 clientes, save/restart, journal).*
