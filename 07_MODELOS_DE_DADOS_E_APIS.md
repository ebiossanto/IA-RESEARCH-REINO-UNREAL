# REINO DIGITAL — Modelos de Dados e APIs v1.0

## 1. RealmManifest

```json
{
  "schema": "realm-manifest/1",
  "realm_id": "uuid",
  "owner_id": "uuid",
  "name": "Meu Reino",
  "created_at": 1760000000,
  "policy_version": 1,
  "public_experiences": ["arena-01"],
  "zones": ["entrance", "arena"],
  "node_policy": "approval-required",
  "territory_policy": "presence-plus-capability",
  "owner_pubkey": "base64",
  "signature": "base64"
}
```

## 2. NodeRecord

```json
{
  "schema": "node/1",
  "node_id": "uuid",
  "realm_id": "uuid",
  "role": ["host", "zone"],
  "pubkey": "base64",
  "status": "active",
  "capabilities": ["wifi", "ble", "ethernet", "cache"],
  "software_version": "0.1.0",
  "last_seen": 1760000000,
  "zone_ids": ["arena"],
  "policy_version": 1,
  "signature": "base64"
}
```

## 3. PlayerRecord

```json
{
  "schema": "player/1",
  "player_id": "uuid",
  "display_name": "Player",
  "pubkey": "base64",
  "status": "active",
  "tags": ["guest"],
  "created_at": 1760000000
}
```

## 4. ExperienceManifest

```json
{
  "schema": "experience/1",
  "experience_id": "arena-01",
  "publisher_id": "uuid",
  "version": "0.1.0",
  "realm_api": ">=1.0 <2.0",
  "entrypoint": "./bin/arena",
  "content_root": "sha256:...",
  "permissions": [
    "network:realm",
    "input:controller"
  ],
  "territorial_scopes": ["zone:arena"],
  "signature": "base64"
}
```

## 5. State model

```json
{
  "realm_id": "uuid",
  "commit_seq": 1042,
  "server_tick": 90812,
  "entities": {},
  "inventories": {},
  "zones": {},
  "events": [],
  "state_root_hash": "sha256:..."
}
```

## 6. Capability API

### CreateInvite

Entrada:

```json
{
  "subject": "player-uuid",
  "scopes": ["experience:arena-01"],
  "expires_in": 3600,
  "presence_required": false
}
```

Saída:

```json
{
  "capability_id": "uuid",
  "token": "base64/cbor",
  "expires_at": 1760003600
}
```

## 7. Node API

### PairNode

```json
{
  "node_public_key": "base64",
  "pairing_code": "123456",
  "requested_roles": ["zone", "relay"]
}
```

A resposta do host inclui o `NodeRecord` assinado.

## 8. Zone API

### ObservePresence

```json
{
  "zone_id": "arena",
  "player_id": "uuid",
  "confidence": "local_reachable",
  "observed_at": 1760000000
}
```

Não registrar coordenadas exatas por padrão.

## 9. Game API

### SendCommand

```json
{
  "experience_id": "arena-01",
  "client_seq": 5001,
  "tick": 90012,
  "type": "move",
  "payload": {
    "x": 0.2,
    "y": -0.7
  }
}
```

O servidor valida antes de transformar em mutação de estado.

## 10. Error envelope

```json
{
  "error": "E_CAPABILITY",
  "request_id": "uuid",
  "retryable": false,
  "message_key": "capability.scope.denied"
}
```

Mensagens apresentadas ao usuário devem ser derivadas de `message_key`, não de texto recebido da rede.

## 11. Versionamento

Schemas usam versionamento semântico de API.

Mudanças breaking devem elevar `major`.

Experiência especifica a faixa de API suportada.

## 12. Bancos

P0 pode manter tabelas:

```text
realms
players
nodes
experiences
capabilities
sessions
zones
commits
journal_meta
```

O journal de estado deve ficar separado da tabela administrativa para facilitar recuperação.

## 13. Auditoria

Eventos administrativos:

- `REALM_CREATED`
- `INVITE_CREATED`
- `PLAYER_AUTHORIZED`
- `PLAYER_REVOKED`
- `NODE_PAIRED`
- `NODE_REVOKED`
- `EXPERIENCE_INSTALLED`
- `POLICY_CHANGED`
- `KEY_ROTATED`

Cada evento recebe:

`event_id, actor, target, timestamp, policy_version, details_hash`.

## 14. API futura de SDK

```text
Realm.current()
Realm.players()
Realm.zones()
Realm.experiences()
Realm.invites()
Realm.events()

Session.open()
Session.close()
Session.sendCommand()

Zone.enter()
Zone.leave()
Zone.onPresence()

Node.list()
Node.health()
Node.requestPairing()
```

Essas interfaces são propostas; não congelar nomes de linguagem até o primeiro repositório funcionar.
