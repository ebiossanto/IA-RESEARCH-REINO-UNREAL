# REINO DIGITAL — Hardware MVP v1.0

> **Nota de continuidade (01/10/2026):** a referência de engenharia para o aparelho físico passou a ser `16_HARDWARE_PLATAFORMA_R1_v1.0.md` (REINO CORE, plataforma R1 x86-64, família Core → Edge → Beacon), conforme `ADENDO_HARDWARE_CONTINUIDADE.md`. Este documento permanece como especificação do **nó de protótipo P0 em Raspberry Pi CM5** (hoje com papel de Edge Node).

## 1. Estratégia

Não fabricar hardware proprietário no início.

Primeiro usar um hardware de desenvolvimento suficientemente próximo do aparelho futuro para validar:

- persistência;
- rede;
- armazenamento;
- controles;
- vídeo;
- execução de experiências;
- função de nó.

## 2. Referência principal P0: Raspberry Pi Compute Module 5

A escolha de referência para o nó/protótipo appliance é o **Raspberry Pi Compute Module 5 (CM5), 8 GB**, com carrier board apropriada.

Segundo a documentação do fabricante, o CM5 usa BCM2712, CPU quad-core Cortex-A76 64-bit a 2,4 GHz, oferece variantes de 2/4/8 GB LPDDR4-4267, opções de 16/32 GB eMMC, PCIe Gen 2 x1, Gigabit Ethernet por implementação de carrier, HDMI 2.0 por carrier e, na variante com rádio, Wi‑Fi 2,4/5 GHz 802.11 b/g/n/ac e Bluetooth 5.0/BLE. A documentação atual do fabricante também registra revisões do datasheet em 2026.

Fonte: Raspberry Pi Compute Module 5 Product Information Portal e datasheet CM5.

## 3. BOM do P0-A — Nó REINO

| Item | Especificação |
|---|---|
| Compute | CM5 8 GB |
| Carrier | carrier de desenvolvimento com HDMI, USB, Ethernet e PCIe |
| Storage OS | eMMC 32 GB, quando disponível |
| Storage games | NVMe 256 GB |
| Network | Gigabit Ethernet + Wi‑Fi onboard |
| Discovery | Bluetooth/BLE |
| Cooling | dissipador + ventilação ativa |
| Power | fonte USB-C adequada ao carrier, com margem de segurança |
| Enclosure | caixa impressa 3D para protótipo |
| Input | 2 controles USB |
| Display | HDMI |

## 4. P0-B — Segundo nó

Mesmo conjunto ou CM5 4 GB se a carga for somente gateway/zone.

Objetivo: reduzir custo experimental depois que a arquitetura funcionar.

## 5. P0-C — Cliente móvel

Um smartphone Android compatível pode ser usado como visitante para validar descoberta local/P2P. Android documenta Wi‑Fi Direct para comunicação direta entre dispositivos e service discovery local.

O smartphone não é dependência obrigatória do produto final.

## 6. Arquitetura física de bancada

```text
             HDMI
               │
        ┌─────────────┐
        │   CM5 HOST  │
        │   REINO     │
        └──────┬──────┘
               │ Ethernet / Wi‑Fi
        ┌──────┴───────┐
        │ Router/AP     │
        └──────┬───────┘
          ┌─────┴─────┐
          │           │
       CM5 NODE    Android
```

Depois substituir o roteador por conexões P2P/overlay para avaliar a territorialização real.

## 7. Sistema operacional P0

Proposta:

**Linux ARM64, Ubuntu Server LTS ou distribuição equivalente**, com:

- systemd;
- Rust toolchain;
- SQLite;
- suporte a QUIC;
- Bluetooth;
- rede IP;
- logs estruturados.

A imagem P0 não precisa ser imutável.

## 8. Arquitetura de software do appliance

```text
Boot
 ↓
OS
 ↓
realm-supervisor
 ├── realm-host
 ├── rnpd
 ├── node-agent
 ├── policy-engine
 ├── identity-service
 ├── content-store
 └── telemetry
```

## 9. Requisitos mínimos de armazenamento

### OS

20–32 GB são suficientes para P0.

### Experiências

256 GB como ponto inicial.

### Produto

512 GB–1 TB deve ser considerado conforme a estratégia comercial da loja.

## 10. Requisitos térmicos

O host deve ser capaz de operar de forma contínua sem throttling térmico durante uma sessão de referência.

Teste:

`CPU/GPU/network load por 2 horas`.

## 11. Requisitos de energia

P0 deve medir:

- idle;
- host sem jogadores;
- 2 jogadores;
- 8 conexões simuladas;
- relay ativo.

Uma das metas de C1 é separar o consumo do “console” do consumo do “nó territorial”.

## 12. Secure boot e raiz de confiança

P0 pode trabalhar com software key store protegido por senha/segredo local.

C1 deve adicionar uma raiz de confiança em hardware quando a cadeia de produto estiver definida.

Não assumir que uma placa ARM genérica possui exatamente o mesmo caminho de secure boot de um PC UEFI/TPM; isso é dependente da plataforma.

## 13. Portas e interfaces recomendadas

- 1× HDMI;
- ≥2× USB;
- 1× Ethernet;
- Wi‑Fi;
- Bluetooth/BLE;
- PCIe/NVMe;
- botão físico de pairing;
- LED de estado.

## 14. Sinais de estado do aparelho

LED/GUI:

- branco: boot;
- azul: Reino ativo;
- verde: visitante conectado;
- amarelo: nó degradado;
- vermelho: erro crítico.

As cores são apenas propostas de UX e podem mudar.

## 15. Botão físico de pairing

Pressionar por 2–5 s:

`PAIRING_WINDOW = 60 s`

Durante a janela, o aparelho aceita o processo de associação de um nó/controle previamente definido.

Isso reduz dependência exclusiva de credenciais digitadas.

## 16. Imagem de produção futura

Possível C1:

- SoC ARM64 ou x86-64;
- 8–16 GB RAM;
- 512 GB NVMe;
- Wi‑Fi moderno;
- Bluetooth moderno;
- 2,5 GbE opcional;
- secure element/TPM;
- armazenamento cifrado;
- secure boot;
- atualização A/B.

Não congelar fabricante do SoC antes de benchmark do P0.

## 17. Critério de adequação do CM5

CM5 é adequado como **plataforma de validação** se conseguir:

1. manter o Realm Host estável;
2. executar a experiência Arena-01;
3. sustentar pelo menos 2 jogadores locais no teste de referência;
4. manter armazenamento persistente;
5. participar como nó;
6. operar continuamente sem throttling inaceitável.

Caso o benchmark gráfico seja insuficiente, manter CM5 para o servidor/nó e migrar somente o cliente gráfico para hardware mais forte.

---

## 11. Extensão LoRa para P0/P1

O appliance deverá prever, no desenho de laboratório, uma interface para transceptor LoRa separado ou integrado, conforme disponibilidade de módulos e requisitos regulatórios.

### Função do rádio

O rádio LoRa não será utilizado como transporte principal do jogo. Sua função inicial é:

- anunciar presença;
- detectar/relatar zona;
- sinalizar eventos;
- manter telemetria de baixa taxa;
- possibilitar experimentos de comunicação direta entre nós.

### Interface

Preferência de protótipo:

```text
CM5
 │
 ├── PCIe/NVMe → armazenamento
 ├── Ethernet → rede principal
 ├── Wi‑Fi → rede local
 ├── Bluetooth/BLE → proximidade
 └── SPI/UART → módulo LoRa
```

O módulo LoRa é tratado como **adapter** do Node Manager; não como dependência do núcleo RNP.

### Requisito de produto

O hardware comercial futuro deverá prever uma estratégia modular de RF, permitindo variantes regionais e certificáveis sem alterar o núcleo lógico do RealmOS/RNP.
