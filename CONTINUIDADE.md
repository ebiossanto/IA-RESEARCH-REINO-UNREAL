# REINO DIGITAL — Continuidade do Desenvolvimento (Unreal)

**Data:** 03/10/2026  
**Função:** ponto de retomada — onde paramos, o que foi decidido e os passos exatos para continuar.

---

## 1. Estado em 03/10/2026

| Item | Estado |
|---|---|
| Documentação | ✅ completa neste repositório (cópia revisada; versão integral no repositório `REINO_DIGITAL`) |
| Protótipo P0 (`20_UNREAL_P0/`) | ✅ *source-complete*; testes do núcleo independente: **PASS** |
| Compilação na UE 5.8 | ❌ nunca executada (ambiente sem engine) |
| Runbook/demo (2 clientes) | ❌ não executado |
| Unreal Engine instalada localmente | ❌ **adiada — decisão de 03/10/2026** |
| Hardware local para demo | ❌ insuficiente (ver seção 3) |

Regra do próprio pacote: ***source-complete P0 ≠ UE-runtime-verified P0***
(`20_UNREAL_P0/Docs/P0_RELEASE_STATUS.md`).

## 2. Por que a instalação foi adiada

- **GPU local:** ATI Radeon HD 2400 XT — Shader Model 4.0 / DirectX 10. A UE 5.8 exige
  **SM5 / DirectX 11+** → o editor não roda nesta máquina.
- **RAM:** 7,7 GB — abaixo do mínimo efetivo (8 GB já consumidos parcialmente pelo SO).
- **Velocidade de download medida em 03/10/2026:** ~276 KB/s → uma engine de 50–100 GB
  levaria de **2 a 5 dias** de download contínuo.
- **Disco:** `C:` com ~26 GB livres (insuficiente para engine); `E:` com ~190 GB
  (destino recomendado).

## 3. Hardware mínimo para retomar com demo

- GPU com **DirectX 11+ / Shader Model 5** (ex.: GT 1030, RX 550 — verificar preço/local)
- **16 GB de RAM** (8 GB é o mínimo absoluto; 32 GB é o recomendado pela Epic)
- SSD com ~100 GB livres para engine + cache (`E:\` já tem espaço)
- Windows 10 22H2+ ou Windows 11 (build atual: 19045 ✓)

## 4. Checklist de retomada (ordem exata)

- [ ] **1. Epic Games Launcher** (exige privilégios de administrador — prompt de UAC):
  - `winget install EpicGames.EpicGamesLauncher --accept-package-agreements --silent`
  - Alternativa offline: instalador já baixado e **verificado** em
    `REINO/instaladores/EpicInstaller-20.3.3.msi`
    (SHA-256 `D55D79710EDFEAA107A62F2EA007BEC1EEEAC8B715A43C2BA3858EEC7BC60337`,
    confere com o manifesto oficial do winget).
- [ ] **2. Visual Studio 2022** com workload de C++ / Game Development (~10 GB) —
  obrigatório para compilar o módulo C++ do projeto.
- [ ] **3. Unreal Engine 5.8** via launcher, instalada em **`E:\Epic Games\`** (não em `C:`).
- [ ] **4. Compilar** — abrir `20_UNREAL_P0/ReinoDigitalP0.uproject` e dar Build;
  registrar a primeira compilação bem-sucedida.
- [ ] **5. Executar o runbook** — `20_UNREAL_P0/Docs/P0_DEMO_RUNBOOK.md`
  (2 clientes em listen server: convite → capability → mutação → save/restart → journal).
- [ ] **6. Registrar evidências** (exigidas por `20_UNREAL_P0/Docs/INTEGRATE_INTO_REINO_DIGITAL.md`):
  versão/build da UE, OS, GPU/CPU/RAM, config de build, resultado do teste com 2 clientes,
  resultado save/restart, inspeção do journal, hash do vídeo.
- [ ] **7. Tag** `P0-UE5.8-verified-YYYYMMDD` — **somente** após o runbook completo em máquina limpa.
- [ ] **8. Opcional (sem engine):** reproduzir os testes do núcleo com o gcc local (16.2),
  compilando `Tests/test_realm_core.cpp` + `Source/ReinoDigitalP0/Core/RealmCore.cpp`
  (esperado: `REINO DIGITAL P0 core tests: PASS`).

## 5. Próximos marcos do projeto (após a engine)

1. **P0 verificado** (evidências da seção 4) → primeira prova executável de ponta a ponta.
2. **Marco M0** (doc 13): RealmID, chave do proprietário, manifest, restauração após
   desligamento — em repositório de código dedicado.
3. **Laboratório R1** (doc 16, seção 52) — orçamento e compra; ver doc 17.

## 6. Regras que continuam valendo

- Alterar qualquer documento exige: nova entrada no diário (doc 19) + recálculo do
  manifesto SHA-256 (doc 18) + commit.
- A tag de verificação do P0 só é criada após o runbook completo (seção 4, passo 7).
- Este repositório é a **cópia revisada** da documentação; a versão integral fica em
  `REINO_DIGITAL` (ambos privados).
