# REINO DIGITAL — RNP LoRa / LoRaWAN Transport Profiles

**Versão:** 0.1  
**Data:** 01/10/2026  
**Status:** PROPOSTA EXPERIMENTAL

## 1. Correção terminológica obrigatória

**LoRa** e **LoRaWAN** não devem ser tratados como sinônimos.

- **LoRa** é uma tecnologia/modulação de camada física de longo alcance, baixa potência e baixa taxa de dados.
- **LoRaWAN** é um protocolo de rede LPWAN que normalmente utiliza topologia **star-of-stars**, com gateways encaminhando mensagens para servidores de rede.

A própria LoRa Alliance descreve LoRaWAN como uma arquitetura star-of-stars; os gateways funcionam como pontes entre dispositivos e o servidor de rede. Fontes: [LoRaWAN Specification](https://lora-alliance.org/about-lorawan-old/) e [LoRaWAN 1.1](https://resources.lora-alliance.org/technical-specifications/lorawan-specification-v1-1).

Consequência para o REINO:

> **LoRa pode ser usada como camada física de proximidade/telemetria; LoRaWAN pode ser usado como uma infraestrutura padronizada de baixo consumo; nenhum dos dois deve ser assumido como transporte do tráfego de jogo em tempo real.**

## 2. Princípio arquitetural

O REINO passa a ter três planos:

```text
                PLANO DE DADOS
          Wi‑Fi / Ethernet / Internet
                     │
                     │
                gameplay
                     │
        ┌────────────┴────────────┐
        │                         │
   PLANO DE CONTROLE          PLANO DE JOGO
        │                         │
   LoRa / LoRaWAN             QUIC/TLS
        │                         │
 descoberta/presença       estado/interação
```

### Plano de controle LoRa

Pode carregar:

- beacon de existência do Reino;
- NodeID temporário;
- ZoneID;
- versão do protocolo;
- presença aproximada;
- solicitação de despertar;
- eventos de entrada/saída de zona;
- pequenos tokens/IDs opacos;
- sincronização de estado de baixa frequência;
- telemetria de nós;
- sinais de emergência/falha;
- anúncio de capacidade.

### Plano de jogo

Não usar LoRa para:

- vídeo;
- áudio de alta qualidade;
- sincronização de movimento de alta frequência;
- transferência de jogos grandes;
- streaming gráfico;
- tráfego intensivo.

Esses dados devem usar Wi‑Fi/Ethernet/Internet ou outro bearer IP adequado.

## 3. Dois perfis RNP

### RNP-LW

Perfil sobre **LoRaWAN**.

Topologia:

```text
Node ──LoRa──> Gateway ──IP──> Network Server ──> Realm
```

Uso principal:

- presença;
- telemetria;
- sinalização territorial;
- inventário de nós;
- eventos esparsos;
- gerenciamento de dispositivos de baixo consumo.

A especificação LoRaWAN 1.1 descreve dispositivos de baixa potência, gateways, Network Server e Application Server e utiliza criptografia simétrica com chaves de sessão derivadas de chaves-raiz. Fonte: LoRa Alliance. 

### RNP-LR-P2P

Perfil experimental utilizando LoRa como rádio P2P, com uma camada de enlace própria e extremamente limitada.

Objetivo:

- testar comunicação direta entre nós REINO;
- permitir descoberta sem gateway;
- permitir store-and-forward de pequenas mensagens;
- construir futuramente uma malha oportunista.

Esse perfil NÃO deve ser chamado de “LoRaWAN mesh”. LoRaWAN padrão é star-of-stars, não uma malha multi-hop nativa.

## 4. Território com LoRa

Uma zona pode ser representada como um conjunto de evidências:

```text
ZonePresence = f(
    beacon,
    tempo,
    intensidade/qualidade do sinal,
    identidade do nó,
    autorização,
    consistência temporal
)
```

O sistema não deve afirmar “o jogador está a exatamente X metros” apenas com RSSI. A distância física deve ser tratada como estimativa, salvo quando outro sensor/tecnologia fornecer evidência espacial mais forte.

## 5. Beacon territorial

Formato lógico mínimo:

```text
REALM_BEACON
  protocol_version
  realm_public_id
  node_ephemeral_id
  zone_hint
  capabilities
  epoch
  nonce
  signature_or_mac
```

O beacon não deve revelar:

- chave privada;
- endereço físico permanente do usuário;
- dados pessoais;
- inventário;
- localização exata sem autorização.

## 6. Privacidade

Usar IDs temporários ou rotativos para reduzir rastreamento persistente por rádio.

A presença deve ser:

```text
DESCOBRÍVEL ≠ AUTORIZADA
```

Encontrar um beacon não concede acesso ao Reino.

## 7. Brasil e rádio

Os parâmetros de frequência e potência precisam ser configurados segundo o plano regional aplicável e a regulamentação local. A documentação da LoRa Alliance identifica o Brasil entre os mercados associados a faixas que incluem AU915-928 e outras faixas, mas o produto final deve passar por validação regulatória e certificação aplicável antes de comercialização.

Não fixar frequência no código do RNP. Criar:

```text
RegionProfile
  country
  band_plan
  channels
  tx_limits
  duty_cycle_or_equivalent
  certification_status
```

## 8. Compatibilidade de hardware

O primeiro nó de desenvolvimento deve possuir:

- transceptor LoRa compatível com SPI/UART;
- antena apropriada;
- capacidade de troca de região/configuração;
- driver Linux;
- timestamp monotônico;
- armazenamento local de pequenos eventos.

## 9. Integração com o Node Manager

```text
Node Manager
 ├── IP Adapter
 │    ├── Ethernet
 │    ├── Wi‑Fi
 │    └── Internet/QUIC
 │
 ├── Nearby Adapter
 │    ├── BLE
 │    ├── Wi‑Fi Direct/Aware
 │    └── outros
 │
 └── Low Rate Adapter
      ├── LoRa P2P
      └── LoRaWAN
```

Isso mantém o RNP independente do rádio.

## 10. Máquina de estado LoRa

```text
SILENT
  ↓
BEACONING
  ↓
DISCOVERED
  ↓
CHALLENGE
  ↓
AUTHENTICATED
  ↓
TERRITORIAL_MEMBER
  ↓
UPLINK/DOWNLINK_EVENTS
  ↓
EXPIRED
```

A autenticação real deve ocorrer no plano seguro de sessão; o beacon é apenas sinalização.

## 11. Critérios para P1

O protótipo deve demonstrar:

1. dois nós detectáveis;
2. beacon assinado ou autenticado;
3. presença territorial sem Internet;
4. troca de pequena mensagem de controle;
5. ingresso autorizado em zona;
6. fallback para Wi‑Fi/Internet para o jogo;
7. recuperação após perda temporária do rádio;
8. ausência de exposição do identificador permanente do usuário.

## 12. Evidência de arquitetura

A arquitetura oficial do Android também demonstra que descoberta e conexão P2P podem ser realizadas sem infraestrutura local em dispositivos compatíveis; Wi‑Fi Direct oferece descoberta de serviços próximos, e Wi‑Fi Aware permite descoberta/conexão direta em dispositivos compatíveis. Essas tecnologias entram como adaptadores alternativos ao LoRa. Fontes: [Android Wi‑Fi Direct](https://developer.android.com/develop/connectivity/wifi/wifi-direct) e [Android Wi‑Fi Aware](https://developer.android.com/develop/connectivity/wifi/wifi-aware).

## 13. Hipótese experimental

O REINO deve tratar LoRa como **sensor/rede territorial de baixa taxa**, não como “Wi‑Fi de longo alcance”. Essa distinção torna a proposta tecnicamente plausível.
