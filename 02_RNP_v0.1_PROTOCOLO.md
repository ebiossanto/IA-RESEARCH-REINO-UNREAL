# RNP v0.1 — Realm Network Protocol

**Status:** experimental / protocolo de aplicação  
**ALPN sugerido:** `rnp/0.1`  
**Data:** 01/10/2026

## 1. Escopo

RNP é o protocolo de aplicação que conecta clientes, hosts e nós de um Reino.

RNP NÃO define o mecanismo criptográfico de transporte do zero. O transporte preferencial é QUIC com TLS 1.3. Para perfis alternativos, o RNP mantém semântica independente do bearer.

## 2. Perfis de transporte

| Perfil | Transporte | Uso |
|---|---|---|
| RNP-T0 | QUIC/TLS 1.3 | Padrão |
| RNP-T1 | TCP/TLS 1.3 | fallback laboratório |
| RNP-T2 | P2P IP | Wi‑Fi Direct/Wi‑Fi Aware/adaptador |
| RNP-T3 | QUIC via relay | remoto/NAT |
| RNP-T4 | overlay multi-hop | P1/P2 |

QUIC oferece streams, controle de fluxo, baixa latência de estabelecimento e migração de caminho; TLS 1.3 protege o canal. Ver RFC 9000 e especificações TLS/QUIC aplicáveis.

## 3. Namespace

IDs são 128 bits aleatórios, representados em hexadecimal ou UUID textual:

- `realm_id`
- `node_id`
- `player_id`
- `experience_id`
- `session_id`
- `capability_id`
- `invite_id`

Não usar MAC address, IMEI ou identificadores físicos permanentes como identificador lógico público.

## 4. Envelope lógico

```text
RNPEnvelope {
  version        u8
  msg_type       u16
  flags          u16
  realm_id       16 bytes
  sender_id      16 bytes
  session_id     16 bytes
  sequence       u64
  payload_len    u32
  payload        bytes
}
```

No transporte QUIC, a camada de transporte fornece confidencialidade e integridade; o envelope fornece semântica, ordenação lógica e controle de replay em nível de aplicação.

## 5. Tipos de mensagem

| Código | Nome | Direção |
|---:|---|---|
| 0x0001 | HELLO | ambos |
| 0x0002 | DISCOVER | broadcast/adaptador |
| 0x0003 | CHALLENGE | host→peer |
| 0x0004 | AUTH | peer→host |
| 0x0005 | AUTHZ | host→peer |
| 0x0006 | SESSION_OPEN | ambos |
| 0x0007 | SESSION_CLOSE | ambos |
| 0x0010 | PING | ambos |
| 0x0011 | PONG | ambos |
| 0x0020 | COMMAND | client→host |
| 0x0021 | EVENT | host→client |
| 0x0022 | SNAPSHOT | host→client |
| 0x0023 | STATE_DELTA | host→client |
| 0x0024 | STATE_HASH | ambos |
| 0x0030 | NODE_JOIN | node→host |
| 0x0031 | NODE_ACCEPT | host→node |
| 0x0032 | NODE_LEAVE | node/host |
| 0x0033 | NODE_HEARTBEAT | ambos |
| 0x0034 | ROUTE_ADVERTISE | node→node |
| 0x0040 | REKEY | ambos |
| 0x0041 | REVOKE | host→peer/node |
| 0x00FF | ERROR | ambos |

## 6. Handshake

Fluxo mínimo:

```text
Peer                         Host
 |                            |
 |------ HELLO -------------->| 
 |<----- CHALLENGE -----------|
 |------ AUTH ---------------->| 
 |<----- AUTHZ ---------------|
 |------ SESSION_OPEN -------->| 
 |<----- SESSION_OPEN_ACK ----|
 |                            |
 |==== application data =====|
```

`AUTH` contém a prova de posse da chave do peer e, quando aplicável, uma capability assinada pelo proprietário.

## 7. Replay protection

Cada sessão usa:

`(session_id, sequence)`

como par anti-replay.

O receptor mantém uma janela deslizante. Mensagens duplicadas são descartadas.

Timestamps são auxiliares; o protocolo NÃO depende de sincronização perfeita de relógios.

## 8. HELLO

```json
{
  "protocol": "rnp/0.1",
  "realm_id": "...",
  "sender_id": "...",
  "role": "client|host|node|relay",
  "features": ["snapshots", "territory", "relay"],
  "max_message": 1048576,
  "nonce": "..."
}
```

JSON acima é representação humana. O wire format alvo para controle é CBOR canônico.

## 9. DISCOVER

Objetivo: anunciar presença mínima sem vazar dados privados.

Proposta de payload:

```json
{
  "protocol": "rnp/0.1",
  "realm_short": "A7K9",
  "node_id": "...",
  "services": ["visit", "arena"],
  "transport_hints": ["lan", "p2p"],
  "key_fingerprint": "..."
}
```

Não anunciar nome completo do proprietário, inventário, localização precisa ou dados pessoais.

## 10. AUTH

Campos:

```text
Auth {
  identity_pubkey
  capability_token
  challenge_echo
  nonce
  proof/signature
}
```

A assinatura cobre um domínio de contexto:

`SIG = Sign(sk, "REINO-RNP-AUTH-v1" || realm_id || session_id || challenge || capability_hash)`

A string de domínio evita reutilização acidental da assinatura em outro protocolo.

## 11. AUTHZ

Resposta do host:

```text
AUTHZ {
  result = ACCEPT | DENY
  granted_scopes[]
  session_expiry
  policy_version
}
```

## 12. COMMAND

```text
Command {
  experience_id
  player_id
  client_seq
  tick
  command_type
  payload
}
```

Comandos críticos podem exigir assinatura adicional da aplicação.

## 13. STATE_HASH

```text
StateHash {
  realm_id
  experience_id
  server_tick
  commit_seq
  state_root_hash
}
```

Se o cliente divergir, solicita `SNAPSHOT`.

## 14. NODE_HEARTBEAT

```text
NodeHeartbeat {
  node_id
  monotonic_uptime
  load_cpu
  load_mem
  link_rtt_ms
  packet_loss_ppm
  territory_cells[]
  software_version
}
```

Não enviar dados precisos de localização por padrão.

## 15. ROUTE_ADVERTISE

```text
RouteAdvert {
  origin_node
  destination_realm
  next_hop
  hop_count
  estimated_rtt_ms
  loss_ppm
  load_score
  expiry
}
```

P1 pode utilizar vetor de distância simples ou Dijkstra com métricas agregadas. A escolha do algoritmo não é congelada por v0.1.

## 16. Erros

Códigos mínimos:

- `E_BAD_VERSION`
- `E_BAD_MESSAGE`
- `E_UNAUTHORIZED`
- `E_EXPIRED`
- `E_REPLAY`
- `E_REVOKED`
- `E_POLICY`
- `E_CAPABILITY`
- `E_NOT_FOUND`
- `E_RATE_LIMIT`
- `E_INTERNAL`

## 17. Limites de segurança

- Limitar tamanho de mensagem.
- Limitar taxa de descoberta.
- Rate limit por IP/nó/sessão.
- Descartar mensagens de IDs revogados.
- Nunca aceitar comando administrativo de cliente com papel comum.
- Nunca confiar em `role` declarado sem verificar a capability.

## 18. Compatibilidade

Um peer DEVE rejeitar ou negociar versões incompatíveis. Extensões desconhecidas são ignoradas somente quando marcadas como opcionais.

## 19. Estado atual do protocolo

RNP v0.1 é uma especificação de projeto, não um padrão público. Antes de produção deve haver:

- testes de interoperabilidade;
- fuzzing dos parsers;
- análise de replay;
- análise de downgrade;
- testes de partição;
- revisão criptográfica;
- documentação formal de invariantes.
