# REINO DIGITAL — Plano de Implementação MVP v1.1

**Versão:** 1.1  
**Data:** 01/10/2026  
**Objetivo:** produzir demonstração técnica apresentável a parceiro estratégico

> **Nota de continuidade (01/10/2026):** o hardware do laboratório passou a seguir `16_HARDWARE_PLATAFORMA_R1_v1.0.md` (REINO CORE R1 em x86-64 + Edge Node CM5 + LoRa Beacon), conforme `ADENDO_HARDWARE_CONTINUIDADE.md`. A seção 5 abaixo remete ao documento 05, que permanece como referência do Edge Node/P0.

## 1. Regra fundamental

Não começar pelo console comercial.

Começar pelo software que prova a arquitetura.

## 2. Stack P0 sugerida

### Host

Linux 64-bit.

### Linguagem do núcleo

Rust, devido à necessidade futura de rede, concorrência e segurança de memória.

### Banco

SQLite para estado local.

### API

gRPC/Protobuf internamente ou API equivalente, com RNP como camada de protocolo externo.

### Transporte

QUIC/TLS 1.3 como transporte principal.

### Cliente inicial

Desktop Linux/Windows para acelerar o desenvolvimento.

### Rádio territorial

Módulo LoRa conectado por SPI/UART ao nó de desenvolvimento.

## 3. Repositório

```text
realm/
├── crates/
│   ├── realm-core/
│   ├── realm-host/
│   ├── realm-client/
│   ├── rnp-core/
│   ├── rnp-transport/
│   ├── identity/
│   ├── policy/
│   ├── state-store/
│   ├── node-manager/
│   ├── discovery/
│   └── lora-adapter/
│
├── experiences/
│   └── arena-01/
│
├── schemas/
├── docs/
├── tests/
└── tools/
```

## 4. Marcos

### M0 — Reino local

Aceite:

- criar RealmID;
- chave do proprietário;
- salvar manifest;
- restaurar após desligamento.

### M1 — Convite

Aceite:

- gerar capability;
- validar assinatura;
- expirar;
- revogar.

### M2 — Multiplayer

Aceite:

- dois jogadores;
- sessão segura;
- estado autoritativo no Host.

### M3 — Descoberta local

Aceite:

- encontrar outro nó;
- trocar metadados mínimos;
- autenticar antes de conceder acesso.

### M4 — LoRa

Aceite:

- beacon territorial;
- recepção por outro nó;
- autenticação/signature/MAC adequado;
- evento de presença;
- nenhum tráfego de gameplay pelo LoRa.

### M5 — Nó territorial

Aceite:

- terceiro aparelho;
- ZoneID;
- entrada/saída de zona;
- fallback pelo IP.

### M6 — Demonstração

Aceite:

```text
ligar
 ↓
abrir Reino
 ↓
detectar jogador
 ↓
autorizar
 ↓
jogar
 ↓
detectar nó LoRa
 ↓
ativar zona
 ↓
continuar jogo pelo canal IP
```

## 5. Hardware P0

Usar o hardware já especificado no documento `05_HARDWARE_MVP_v1.0.md` e adicionar um módulo LoRa adequado à região de operação.

Para o protótipo no Brasil, a configuração final de RF deve ser verificada segundo requisitos regulatórios e de certificação locais.

## 6. Métricas

### Protocolo

- taxa de mensagens inválidas;
- tempo de handshake;
- reconnect;
- perda de pacotes;
- replay rejection.

### Território

- discovery success rate;
- false presence;
- false absence;
- tempo de entrada em zona;
- tempo de expiração.

### Experiência

- tempo desde ligar até jogar;
- número de passos para convidar;
- recuperação após desconexão.

## 7. Primeiro jogo: Arena-01

Jogo deliberadamente simples.

Requisitos:

- 2 jogadores;
- uma arena;
- partida < 10 minutos;
- estado pequeno;
- sem streaming;
- persistência de resultado.

## 8. Critério de sucesso do MVP

O projeto passa do MVP conceitual para protótipo apresentável quando três coisas estiverem demonstradas simultaneamente:

1. **o Reino é persistente**;
2. **o jogador é autenticado e autorizado**;
3. **um nó físico pode alterar o estado territorial sem transportar o gameplay principal.**

## 9. Próximo salto

Depois do M6:

- segundo jogo;
- relay remoto;
- três ou mais nós;
- replicação limitada;
- portal entre Reinos;
- integração experimental com a plataforma de distribuição;
- appliance dedicado.
