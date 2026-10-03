# REINO DIGITAL — Checklist de PI: Execução e Evidências v1.0

**Versão:** 1.0
**Data:** 01/10/2026
**Status:** EVIDÊNCIAS PRÉ-CONTATO
**Base:** execução da seção 4 do documento `11_PI_E_PROTECAO_NEGOCIACAO_v1.0.md`

---

## 1. Objetivo

Registrar, com evidências verificáveis, a execução do checklist de propriedade intelectual **antes do primeiro contato** com a empresa-alvo ou qualquer outra empresa, evitando que o projeto seja apresentado como uma ideia sem documentação de autoria, datas e proteção.

---

## 2. Checklist executado (doc 11, seção 4)

| Item do checklist | Status | Evidência |
|---|---|---|
| Nome e identidade do projeto | ✅ | `REINO DIGITAL`, `RNP` (Realm Network Protocol) — docs `00`, `02`, `README` |
| Autor/contribuidores documentados | ✅ | Seção 3 deste documento — nome e e-mail confirmados em 01/10/2026 |
| Repositório privado | ✅ | Git local + repositório remoto `github.com/ebiossanto/REINO_DIGITAL` — criado **privado** em 01/10/2026, público em 02/10/2026 e **retornado a privado** no mesmo dia; sem credenciais, senhas ou segredos versionados |
| Versão congelada da documentação | ✅ | Seção 5 (manifesto SHA-256) + tags Git `v1.0-docs` e `v1.1-hardware` |
| Cópia de segurança | ✅ | Seção 6 (ZIP de backup no Desktop) |
| Hash dos documentos críticos | ✅ | Seção 5 — SHA-256 de todos os arquivos |
| Diário de desenvolvimento | ✅ | `19_DIARIO_DE_DESENVOLVIMENTO.md` |
| Vídeo do protótipo | ⏳ | Não existe — depende do marco M6 (doc 13) |
| Busca preliminar de anterioridade | ✅ | Seção 7 — varredura preliminar, conclusões e limites |
| Consulta com especialista em PI | ⏳ | **Ação humana pendente** — ver seção 8 |

**Legenda:** ✅ executado · ✅ parcial executado com pendência explícita · ⏳ pendente (ação humana ou dependência técnica)

---

## 3. Identidade e autoria

| Campo | Valor |
|---|---|
| Nome do projeto | **REINO DIGITAL** |
| Protocolo | **RNP — Realm Network Protocol** (v0.1) |
| Nome comercial sugerido | REINO / REINO DIGITAL (⚠ registro de marca a verificar — seção 8) |
| Autor | **Euzébio Soares dos Santos** |
| E-mail de contato | euambiente@gmail.com |
| GitHub | ebiossanto |
| Contribuidores | Nenhum outro contribuidor registrado até esta versão |
| Data de origem documentada | 01/10/2026 (primeira entrada do diário, doc 19) |
| Natureza dos ativos | documentação técnica, especificação de protocolo, estratégia comercial; **ainda sem código** |

---

## 4. Classes de divulgação (resumo do doc 11, seção 3)

Antes de enviar qualquer material, classificar:

| Classe | Exemplos | Pode sair sem NDA? |
|---|---|---|
| **Público** | brief (doc 15), deck de 10 slides, dossiê executivo (doc 10), pitch (doc 12), diagramas simplificados | ✅ Sim |
| **Restrito** | arquitetura detalhada (00/01), protocolo completo (02), segurança (03), LoRa profile (09) | ⚠ Só sob interesse + regime adequado |
| **Confidencial** | segredos de implementação, material de diligência, futuro código | ❌ Não, sem acordo |

**Materiais desta entrega classificados como PÚBLICOS:** `deck de apresentação`, docs `10`, `12`, `15`.
**Observação:** o deck deliberadamente omite o handshake RNP e detalhes de segurança (mantidos na classe restrito).

---

## 5. Versão congelada — manifesto de hashes (SHA-256)

Gerado em 01/10/2026. Qualquer alteração posterior destes arquivos invalida o hash e deve gerar nova versão + nova entrada no diário.

**Data do cálculo:** 01/10/2026 — algoritmo SHA-256 (arquivo por arquivo, exceto este manifesto, cujo hash fica registrado no commit Git).

| Arquivo | SHA-256 |
|---|---|
| `00_CONTINUIDADE_MESTRA.md` | `3dcf849b2f0293b73e27b933f49c62f8800944b3fc7d32062fca8c90810c6f10` |
| `01_ESPECIFICACAO_TECNICA_v1.0.md` | `f6b8b85f8fc863ed566745a211e14f811fa1c2c609592cf5716817b73038775a` |
| `02_RNP_v0.1_PROTOCOLO.md` | `df461f1bfec235a42468b59646be1cd24cb66da812ff4f1c991ecc5b5621e0f3` |
| `03_CRIPTOGRAFIA_SEGURANCA_v1.0.md` | `fabe6f0d7da2d29f64e49c00bccbce6fed8be18dbbb54f829d4f2c3d33708793` |
| `04_MALHA_TERRITORIAL_v1.0.md` | `34820a830718b9d9c3948438f40ec502097dca05fd1c97918df0e5f4280aadeb` |
| `05_HARDWARE_MVP_v1.0.md` | `d4d8212f41f6fe30b5e66ff59c117608876cba1c970d9aab8dd497fd3db2b5f7` |
| `06_ROADMAP_TESTES_v1.0.md` | `27af4d9d7ef3345c1d5b9c95195eb439be66ca490e10d055dd698d7a04b626bc` |
| `07_MODELOS_DE_DADOS_E_APIS.md` | `8f004dbdaca071e6d27a46995d78b4b17d86842f3f6ef1d8c1c5f19ae845687b` |
| `08_ESTRATEGIA_LICENCIAMENTO_ROYALTIES_v1.0.md` | `96189d8da1b2bf4b0350f37769b5f965979d96958358b9ec783b4144bff9f0cd` |
| `09_RNP_LORA_PROFILE_v0.1.md` | `b36c4539aa837e7b1538a883b100c2c612d413d7f89c6af6e143c5abfdb77ff0` |
| `10_DOSSIE_EXECUTIVO_v1.0.md` | `84afc4144958c9780b72d80282045e25032a0070ad029c4a281be7da275e7bed` |
| `11_PI_E_PROTECAO_NEGOCIACAO_v1.0.md` | `fa8f4969e08b1898e2767138793e01db94847d329c25cfef21979635ea98e6b0` |
| `12_PITCH_20_MINUTOS.md` | `6c0bdc66f2a53c648e4f072fba0642c590e0906716c7de61f7d73445f14e640b` |
| `13_PLANO_MVP_IMPLEMENTACAO_v1.1.md` | `25ef67dc4b7ea9dc7cefa9a307e34d6cbffd7e4a4a0e450a6c692c6d3e267f1e` |
| `14_TERM_SHEET_MODELO.md` | `616bcde11358881636a670df1c54b50961022d429f9fbd3b764a8135bb4d504b` |
| `15_BRIEF_NAO_CONFIDENCIAL.md` | `0c399d5ff18220204e8176bcbe1336b1da2a4897fd962cd6a008ef6b6d65a51c` |
| `16_HARDWARE_PLATAFORMA_R1_v1.0.md` | `9a684937c82a2d3ae899dd22af88c9b010862765235cf4257929411a1ba4c7ca` |
| `17_ORGANIZACAO_FEITOS_E_PENDENCIAS.md` | `2b4db5bf3af340d848cffc6213b7f83b79150c6287b656ae50418c13f957603c` |
| `19_DIARIO_DE_DESENVOLVIMENTO.md` | `b697d3a9ce0e6aabad97c0f944eb32b9749ccfdb54dc55547231f4daaa2893e7` |
| `ADENDO_HARDWARE_CONTINUIDADE.md` | `f48bcd9b1e5484bebce5c77c92ae29608de88257f38cff529d4c9e99c8429fde` |
| `CONTINUIDADE.md` | `892c095c28b653e52b773418c3a8c018a76c08232e7d2b75d761812028df6e17` |
| `README.md` | `89002499a0853f12acfec6e5ec7222fa5c9403539fc1ec253750a2e09a6be026` |

---

## 6. Cópia de segurança e repositório

| Item | Detalhe |
|---|---|
| Cópia de segurança | `C:\Users\Euzébio Soares\Desktop\REINO_DIGITAL_v1.0_BACKUP_2026-10-01.zip` (ZIP do pacote completo gerado em 01/10/2026) |
| Repositório | Git local no diretório do pacote, inicializado em 01/10/2026, com commits datados e tags `v1.0-docs` e `v1.1-hardware` |
| Repositório remoto | ✅ **github.com/ebiossanto/REINO_DIGITAL** — **privado** (público em 02/10/2026, revertido no mesmo dia) — sem credenciais, senhas ou segredos versionados |
| Pendência | Definir licença do próprio repositório (doc 11, seção 2.B — "licença claramente definida") |

---

## 7. Busca preliminar de anterioridade (01/10/2026)

> **Natureza:** varredura preliminar on-line, feita para orientar — **não constitui parecer de anterioridade nem análise de liberdade de uso (FTO)**.

### 7.1 Produtos e serviços adjacentes (estado da técnica)

| Produto | O que faz | Diferença em relação ao REINO |
|---|---|---|
| Minecraft Realms / servidores hospedados | Mundo persistente **hospedado pelo provedor** | O Reino é hospedado em dispositivo **de propriedade do jogador**, com identidade e políticas próprias |
| streaming de jogo em rede | Transmite jogo do PC de um amigo | Sessão de streaming; sem mundo persistente, capacidades de autorização nem camada territorial |
| Servidores caseiros (DIY) | Quem tem técnica hospeda o próprio servidor | Sem modelo de Reino, capabilities, convites assinados, nós territoriais ou protocolo próprio |
| Roblox / nuvem de jogos | Plataforma central executa experiências | Centralizado; o REINO é descentralizado no dispositivo do usuário |
| LAN party / Wi‑Fi Direct multiplayer | Multiplayer local por proximidade | Sem persistência, autorização criptográfica nem território distribuído |

### 7.2 Patentes localizadas na varredura (referências para revisão profissional)

| Referência | Assunto | Por que importa |
|---|---|---|
| US 6745236 — "Networked computer game system with persistent playing objects" | Objetos persistentes em jogos em rede | Família mais próxima do conceito de "persistência"; distingue-se por hospedagem em aparelho do usuário + autorização por capability |
| US 9805067B1 — arquitetura P2P para multiplayer | Multiplayer peer-to-peer | Relevante ao plano de transporte; revisar escopo das reivindicações |
| US 10706678B2 — "Portable intermediary trusted device" | Dispositivo intermediário confiável em jogos | **Revisar com prioridade** — device que mediae interações pode ser semanticamente próxima de um "nó" |
| Patentes Niantic (jogos baseados em localização, map tiles) | Jogo + presença física usando posição real | O REINO **deliberadamente evita** geolocalização precisa (presença topológica) — distinção clara, mas a família precisa ser examinada |
| Patente Sony — co-op local para eventos presenciais | Multiplayer por proximidade em eventos | Demonstra que "proximidade = sessão" já é alvo de pedidos; revisar |

### 7.3 Distinções do REINO (conforme estrutura do doc 11, seção 5)

- **Conceito similar existe:** mundos persistentes e jogos por proximidade são campos conhecidos — **não afirmar** que "nunca fez nada parecido".
- **Combinação proposta distingue-se por:** Reino hospedado em aparelho do próprio jogador; identidade criptográfica do Reino (Ed25519); capabilities com escopo mínimo, TTL e revogação em 3 níveis; nós territoriais operados pelo usuário; separação de planos (gameplay em IP × controle em LoRa); ausência deliberada de GPS.
- **Reivindicações técnicas a proteger:** candidatos são mecanismos concretos (ex.: beacon territorial autenticado + fallback IP; capability condicionada a evidência de zona; journal+snapshot com hash canônico sob autoridade única) — decisão de depósito é do especialista de PI.

### 7.4 Limites e próxima etapa

- A busca cobriu duas consultas amplas on-line; **não** substitui busca em bases patentárias (INPI, USPTO, Espacenet/EPO) com classes IPC/CPC e termos técnicos.
- **Próxima etapa:** contratar busca profissional de anterioridade + consultoria de PI antes de revelar material restrito (seção 8).

---

## 8. Pendências de ação humana

- [ ] **Consulta com especialista em PI** (patente, marca, registro de programa de computador)
- [ ] **Busca profissional de anterioridade** (INPI/USPTO/EPO) com classes e termos técnicos
- [ ] **Registro de marca** — verificar disponibilidade de `REINO DIGITAL` / `REINO`
- [x] **Repositório remoto privado** — github.com/ebiossanto/REINO_DIGITAL (privado; público em 02/10/2026, revertido no mesmo dia)
- [ ] Definição de licença do repositório
- [x] Conteúdo restrito revisado — repositório retornou à visibilidade privada em 02/10/2026; docs 02/09 (handshake RNP, classificados como "restrito" no doc 11, seção 3) voltam a estar protegidos
- [ ] **Confirmar autoria** (nome, e-mail) — seção 3
- [ ] **Vídeo do protótipo** — após o marco M6
- [ ] Decidir **momento de depósito** (provisional/prior art) antes da divulgação pública, se houver intenção de patentear

---

## 9. Observação jurídica

Este documento é registro interno de execução de checklist e evidências de data. Não constitui parecer jurídico, opinião de anterioridade nem garantia de proteção. Antes de qualquer acordo, opção, licença, cessão ou divulgação de material não público, consultar profissional habilitado em propriedade intelectual e contratos de tecnologia (doc 11, seção 13; doc 08, seção 12).

> **Princípio (doc 11):** *Primeiro preservar direitos. Depois revelar. Depois demonstrar. Depois negociar.*
