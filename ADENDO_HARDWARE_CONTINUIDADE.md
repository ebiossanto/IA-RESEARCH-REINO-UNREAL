# ADENDO — CONTINUIDADE DO HARDWARE REINO DIGITAL

A partir de 2026-10-01, o documento `16_HARDWARE_PLATAFORMA_R1_v1.0.md` torna-se a referência de engenharia para o aparelho físico.

## Decisões incorporadas

- O produto físico inicial é o `REINO CORE`.
- O objetivo principal do hardware é hospedar um Reino persistente e permitir seu desenvolvimento, não somente executar jogos.
- `Device_ID`, `Realm_ID`, `Owner_ID` e `Player_ID` são entidades distintas.
- O Reino deve poder ser recuperado/migrado entre aparelhos.
- R1 usa uma plataforma x86-64 como referência de laboratório.
- O armazenamento do Reino é separado do armazenamento do sistema.
- Ethernet e Wi-Fi são canais primários para gameplay.
- LoRa é canal de presença/controle territorial, não gameplay.
- LoRa P2P e LoRaWAN são perfis diferentes.
- UWB e LTE/5G ficam como expansões.
- A família de nós é `Core → Edge → Beacon`.
- O R1 deve possuir SDK, APIs, sandbox, observabilidade e modo simulador de vários nós.
- O hardware comercial C1 só deve ser desenhado após validação do R1.

## Experimento prioritário

`PRESENÇA → DESCOBERTA → AUTORIZAÇÃO → CANAL RÁPIDO → GAMEPLAY`

O experimento deve ser realizado com um Core, um Edge e um Beacon, mantendo o jogo no canal de banda larga e a presença territorial no canal de baixa taxa.
