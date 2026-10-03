# REINO DIGITAL — Especificação Técnica v1.0

**Status:** DRAFT / FROZEN FOR P0 ARCHITECTURE  
**Data:** 01/10/2026

## 1. Objetivo

Definir os componentes mínimos e as interfaces necessárias para implementar o primeiro protótipo do REINO DIGITAL.

## 2. Componentes

| ID | Componente | Função | P0 |
|---|---|---|---|
| C01 | Realm Host | Autoridade do Reino | MUST |
| C02 | Realm Client | Interface/jogador | MUST |
| C03 | RNP Stack | Comunicação aplicação | MUST |
| C04 | Identity Service | Identidade criptográfica | MUST |
| C05 | Policy Engine | Autorização | MUST |
| C06 | State Store | Persistência | MUST |
| C07 | Content Store | Jogos/experiências | MUST |
| C08 | Node Manager | Nós territoriais | SHOULD |
| C09 | Discovery Adapter | Descoberta local | SHOULD |
| C10 | Relay Service | Acesso remoto | OPTIONAL |
| C11 | Mesh Router | Multi-hop | P1 |

## 3. Processo de inicialização do Reino

```text
factory/reset
    ↓
generate RealmID
    ↓
generate owner identity
    ↓
create RealmManifest
    ↓
initialize StateStore
    ↓
create default zones
    ↓
activate host
```

## 4. Estrutura de diretórios

```text
/realm/
  manifest.cbor
  identity/
    realm_ed25519.pub
    realm_ed25519.key.enc
  state/
    realm.sqlite
    journal/
    snapshots/
  content/
    objects/
  nodes/
  logs/
  backups/
```

A chave privada NUNCA deve permanecer em texto claro em storage de produção. P0 pode usar uma chave protegida por segredo local; C1 deve usar secure element/TPM/TEE conforme plataforma.

## 5. Ciclo de vida do conteúdo

```text
DISCOVER PACKAGE
    ↓
VERIFY SIGNATURE
    ↓
VERIFY HASH
    ↓
CHECK COMPATIBILITY
    ↓
CHECK PERMISSIONS
    ↓
INSTALL
    ↓
SANDBOX
    ↓
RUN
```

## 6. Regras de autoridade

- O Realm Host é a autoridade do `realm_state` no P0.
- Um cliente envia comandos; não grava diretamente no StateStore.
- Um nó secundário envia propostas/telemetria; não altera estado canônico sem autorização.
- Toda transação persistente recebe `commit_seq` monotônico.
- Após commit, o host grava journal antes de confirmar a mutação ao cliente.

## 7. Tick e sincronização de jogo

P0 recomendado:

- simulação autoritativa: 30 Hz;
- snapshots de estado: 10–20 Hz;
- heartbeats: 1–2 Hz;
- input: até 30–60 Hz dependendo da experiência;
- reconnect backoff: 250 ms → 500 ms → 1 s → 2 s → 4 s, limitado a 10 s.

Esses números são parâmetros iniciais de engenharia, não resultados medidos.

## 8. Modelo de comando

```text
Command {
  realm_id
  session_id
  player_id
  client_seq
  client_tick
  command_type
  payload
  payload_hash
}
```

O host rejeita:

- sequência duplicada;
- sessão inválida;
- capability incompatível;
- comando fora da janela aceita;
- schema incompatível;
- payload cujo hash não corresponde ao conteúdo.

## 9. Modelo de snapshot

```text
Snapshot {
  realm_id
  commit_seq
  server_tick
  state_root_hash
  entities[]
  zone_states[]
}
```

O cliente pode pedir snapshot integral quando detectar divergência de hash.

## 10. Falhas

### Falha do cliente

A sessão é encerrada. Estado persistido permanece.

### Falha do jogo

O supervisor encerra o processo e registra crash. O Reino não é encerrado.

### Falha do host

O sistema restaura do último snapshot + journal.

### Falha de nó

O Node Manager marca `DEGRADED` ou `OFFLINE` e recalcula a disponibilidade territorial.

### Falha de rede

A sessão entra em `DEGRADED`; reconexão tenta restabelecer. A experiência decide se pausa, migra ou termina.

## 11. Regra territorial

Uma experiência P1 pode solicitar:

```text
presence_scope = zone:ARENA_02
```

O Policy Engine verifica uma evidência de presença atual.

Importante: RSSI/proximidade é uma evidência suscetível a spoofing e variação física. Permissões de alto valor NÃO devem depender apenas dela.

## 12. Observabilidade

Cada serviço DEVE produzir logs estruturados:

- `timestamp_monotonic`;
- `timestamp_wall` opcional;
- `realm_id`;
- `node_id`;
- `session_id`;
- `event_type`;
- `severity`;
- `trace_id`.

Nunca registrar chaves privadas, tokens completos ou conteúdo pessoal desnecessário.

## 13. API lógica

### Realm API

`CreateRealm()`  
`GetRealmManifest()`  
`UpdateRealmPolicy()`  
`ListExperiences()`  
`InstallExperience()`

### Session API

`CreateInvite()`  
`AcceptInvite()`  
`OpenSession()`  
`CloseSession()`

### Node API

`PairNode()`  
`RevokeNode()`  
`ListNodes()`  
`GetNodeHealth()`

### Game API

`OpenExperience()`  
`SendCommand()`  
`SubscribeState()`  
`RequestSnapshot()`

## 14. Segurança por princípio

O sistema assume que:

- a rede pode ser hostil;
- clientes podem ser maliciosos;
- experiências podem conter bugs;
- pacotes podem ser adulterados;
- nós podem ficar offline ou comprometidos.

Portanto, a confiança deve ser explícita e revogável.
