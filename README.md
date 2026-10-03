# REINO DIGITAL — Documentação Completa + Protótipo Unreal

**Versão:** 1.1 — 03/10/2026  
**Status:** DRAFT DE ENGENHARIA / BASE PARA PROTÓTIPO  
**Projeto:** plataforma de mundos digitais pessoais com presença territorial por nós de rede  
**Autor:** Euzébio Soares dos Santos — euambiente@gmail.com  
**Repositório:** https://github.com/ebiossanto/REINO-Unreal (privado)  
**Nota:** cópia revisada da documentação principal, sem referências a parceiros específicos. A versão integral (com a estratégia comercial original) permanece no repositório privado `REINO_DIGITAL`.

## Documentos

1. `00_CONTINUIDADE_MESTRA.md` — documento principal, visão, decisões, requisitos, arquitetura e plano de desenvolvimento.
2. `01_ESPECIFICACAO_TECNICA_v1.0.md` — especificação funcional e técnica consolidada.
3. `02_RNP_v0.1_PROTOCOLO.md` — especificação do Realm Network Protocol.
4. `03_CRIPTOGRAFIA_SEGURANCA_v1.0.md` — identidade, convites, autorização, proteção do estado e modelo de ameaças.
5. `04_MALHA_TERRITORIAL_v1.0.md` — descoberta, nós, zonas de presença, roteamento e expansão territorial.
6. `05_HARDWARE_MVP_v1.0.md` — hardware de referência, sistema operacional, BOM inicial e laboratório.
7. `06_ROADMAP_TESTES_v1.0.md` — backlog, critérios de aceitação, testes e sequência de implementação.
8. `07_MODELOS_DE_DADOS_E_APIS.md` — modelos de dados, manifestos e APIs do primeiro SDK.

## Ordem recomendada

Começar por `00_CONTINUIDADE_MESTRA.md`, depois `01_ESPECIFICACAO_TECNICA_v1.0.md` e `02_RNP_v0.1_PROTOCOLO.md`. A implementação do P0 deve seguir `06_ROADMAP_TESTES_v1.0.md`.

## Princípio de engenharia

O projeto não começa fabricando um console. Primeiro prova-se o conceito em dispositivos de desenvolvimento:

**Reino → convite → entrada → experiência multiplayer → persistência → descoberta local → múltiplos nós.**

Somente depois de esses invariantes funcionarem é que o hardware dedicado passa a ser especificado para produto.

## Status e nomenclatura

- **MUST / DEVE:** requisito obrigatório nesta versão.
- **SHOULD / DEVERIA:** recomendação forte.
- **MAY / PODE:** opcional.
- **P0:** protótipo mínimo funcional.
- **P1:** protótipo territorial.
- **P2:** versão distribuída experimental.
- **C1:** candidato a produto.

## Fontes técnicas externas de referência

- Android Developers — Wi‑Fi Direct e descoberta de serviços P2P: https://developer.android.com/develop/connectivity/wifi/wifi-direct e https://developer.android.com/develop/connectivity/wifi/nsd-wifi-direct
- IETF RFC 9000 — QUIC: https://www.rfc-editor.org/rfc/rfc9000
- IETF RFC 9846 — TLS 1.3 (atualização de 2026 de RFC 8446): https://www.rfc-editor.org/info/rfc9846
- IETF RFC 8032 — EdDSA/Ed25519: https://www.rfc-editor.org/info/rfc8032
- IETF RFC 7748 — X25519: https://www.rfc-editor.org/info/rfc7748
- IETF RFC 5869 — HKDF: https://www.rfc-editor.org/info/rfc5869
- IETF RFC 8439 — ChaCha20-Poly1305: https://www.rfc-editor.org/info/rfc8439
- Raspberry Pi — Compute Module 5: https://pip.raspberrypi.com/categories/944-raspberry-pi-compute-module-5
- Bluetooth SIG — visão geral e Core 6.3: https://www.bluetooth.com/learn-about-bluetooth/tech-overview/ e https://www.bluetooth.com/bluetooth-resources/bluetooth-core-6-3-technical-overview/

**Nota:** as referências externas documentam tecnologias existentes; não significam que o RNP ou a arquitetura REINO sejam padrões existentes. O protocolo RNP aqui especificado é uma proposta de engenharia deste projeto.

## Documentos adicionados — Estratégia Comercial e LoRa

9. `08_ESTRATEGIA_LICENCIAMENTO_ROYALTIES_v1.0.md` — estratégia de abordagem, público-alvo, pedidos comerciais, royalties e formato da reunião.
10. `09_RNP_LORA_PROFILE_v0.1.md` — integração técnica de LoRa/LoRaWAN ao RNP e correção da distinção LoRa × LoRaWAN.
11. `10_DOSSIE_EXECUTIVO_v1.0.md` — dossiê não confidencial para primeira apresentação.
12. `11_PI_E_PROTECAO_NEGOCIACAO_v1.0.md` — organização de ativos, divulgação, PI e pontos de negociação.
13. `12_PITCH_20_MINUTOS.md` — roteiro de apresentação.
14. `13_PLANO_MVP_IMPLEMENTACAO_v1.1.md` — caminho de implementação até uma demonstração apresentável.

## Nova decisão arquitetural — LoRa

O REINO suporta LoRa/LoRaWAN como **camada de baixa taxa para descoberta, presença e sinalização territorial**. O gameplay continuará no plano IP (Wi‑Fi/Ethernet/Internet) ou em outro bearer de maior capacidade.

LoRaWAN não é tratado como uma malha mesh: a arquitetura padrão é star-of-stars. Uma futura malha direta poderá usar um perfil RNP-LR-P2P experimental sobre LoRa, sem chamar isso de LoRaWAN mesh.

## Nova estratégia comercial

A abordagem para a empresa-alvo passa a priorizar:

**PoC pago → licença estratégica → royalties**

com aquisição ou desenvolvimento conjunto como alternativas, e investimento apenas como opção de startup.
15. `14_TERM_SHEET_MODELO.md` — roteiro de termos comerciais para licença, royalties, PoC, aquisição ou investimento.
16. `15_BRIEF_NAO_CONFIDENCIAL.md` — texto-base para o primeiro contato, sem revelar detalhes sensíveis.
17. `16_HARDWARE_PLATAFORMA_R1_v1.0.md` — especificação profunda do hardware Core/Edge/Beacon; referência de engenharia do aparelho físico (REINO CORE, R1).
18. `ADENDO_HARDWARE_CONTINUIDADE.md` — decisões consolidadas de hardware e experimento prioritário.
19. `17_ORGANIZACAO_FEITOS_E_PENDENCIAS.md` — controle de trabalho: o que já foi feito, o que falta e o plano até a apresentação.
20. `18_PI_CHECKLIST_EVIDENCIAS_v1.0.md` — checklist de propriedade intelectual executado, com hashes, cópia de segurança e busca preliminar de anterioridade.
21. `19_DIARIO_DE_DESENVOLVIMENTO.md` — diário de desenvolvimento como evidência de autoria e datas.

## Continuidade — como retomar

- `CONTINUIDADE.md` — estado em 03/10/2026, decisões tomadas (instalação da Unreal Engine adiada) e checklist exato de retomada: Epic Games Launcher, Visual Studio 2022, Unreal Engine 5.8 em `E:\`, compilação do P0 e execução do runbook com registro de evidências.

## Material de apresentação (não incluído aqui)

- O deck de 10 slides e o pacote de divulgação não-confidencial ficam fora deste repositório — são materiais de abordagem comercial, sem relevância para o trabalho de engenharia.

## Protótipo executável (código)

- `20_UNREAL_P0/` — protótipo **P0 para Unreal Engine 5.8** (C++), primeira camada de prova executável: Realm persistente acima do jogo, papéis owner/visitor com capabilities escopadas, replicação autoritativa, snapshot `USaveGame`, journal append-only, scripts host/client e testes do núcleo independente de engine (`REINO DIGITAL P0 core tests: PASS`). Status: *source-complete*, **ainda não compilado na UE 5.8** — ver `20_UNREAL_P0/Docs/P0_RELEASE_STATUS.md`.
