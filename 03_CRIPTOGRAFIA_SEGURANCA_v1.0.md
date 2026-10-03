# REINO DIGITAL — Criptografia e Segurança v1.0

## 1. Objetivo

Construir um modelo de confiança em que a posse do Reino, a autorização de jogadores e a participação de nós sejam verificáveis e revogáveis.

## 2. Princípio

A arquitetura separa três coisas:

1. **Identidade:** quem assina.
2. **Autorização:** o que é permitido.
3. **Canal:** como os dados transitam com confidencialidade/integridade.

Não misturar esses conceitos.

## 3. Hierarquia de identidades

```text
Device Root / Secure Element
          │
          ├── Realm Owner Key
          │       │
          │       ├── Invite Capabilities
          │       ├── Node Authorization
          │       └── Realm Policy
          │
          └── Device/Node Identity
```

### P0

Pode utilizar:

- chave Ed25519 do Reino;
- chave Ed25519 do nó;
- armazenamento protegido localmente.

### C1

Preferir root of trust em secure element, TPM ou TEE, com secure/measured boot. Sistemas appliance podem usar arquiteturas desse tipo; a documentação do Ubuntu Core descreve secure boot e raízes de confiança em hardware/software.

## 4. Primitivas propostas

### Assinatura

Ed25519/EdDSA.

### ECDH

X25519 quando uma troca de segredo de aplicação for necessária.

### Derivação

HKDF.

### AEAD

ChaCha20-Poly1305 quando for necessário um canal AEAD adicional fora do transporte protegido.

### Hash

SHA-256 para identificação de conteúdo e estado.

Essas escolhas se apoiam em especificações IETF existentes. Ver RFC 8032, RFC 7748, RFC 5869 e RFC 8439.

## 5. Canal de transporte

O P0 DEVE preferir:

`QUIC + TLS 1.3`.

QUIC integra a negociação criptográfica com TLS e fornece proteção de pacotes; TLS 1.3 é a base padronizada para confidencialidade, integridade e autenticação do canal.

RNP não deve inventar outro handshake para substituir TLS.

## 6. Realm Owner Key

A chave do proprietário assina:

- RealmManifest;
- node authorization;
- capability tokens;
- policy updates;
- revogações administrativas.

Rotação planejada:

`K_owner_v1 → K_owner_v2`

mantendo um certificado/manifesto de transição assinado pela chave anterior, quando possível.

## 7. Capability token

Modelo:

```json
{
  "type": "RIT1",
  "capability_id": "uuid",
  "issuer": "realm_owner_id",
  "subject": "player_id",
  "realm_id": "realm_id",
  "scopes": [
    "experience:arena-01",
    "zone:arena-02"
  ],
  "constraints": {
    "max_players": 1,
    "presence_required": true
  },
  "not_before": 1760000000,
  "expires_at": 1760007200,
  "nonce": "random",
  "signature": "..."
}
```

A assinatura deve abranger a representação canônica do token.

## 8. Least privilege

Scopes sugeridos:

- `realm:discover`
- `realm:visit`
- `experience:run:<id>`
- `zone:enter:<id>`
- `voice:use`
- `camera:use`
- `node:relay`
- `node:cache`
- `node:execute`
- `admin:invite`
- `admin:revoke`

Um jogo comum NÃO recebe `admin:*`.

## 9. Revogação

Existem três níveis:

### Capacidade

Revogar `capability_id`.

### Identidade

Revogar `player_id` ou `node_id`.

### Realm

Rotacionar chave e invalidar geração de política.

O host mantém um `policy_version` monotônico. Tokens podem conter a versão mínima de política aceita.

## 10. Anti-replay

Requisitos:

- nonce aleatório em handshakes;
- `sequence` por sessão;
- janela anti-replay;
- expiração de capability;
- não aceitar timestamp como prova única.

## 11. Privacidade

O sistema não deve publicar identificadores pessoais ou localização precisa em broadcasts.

Discovery deve revelar somente:

- existência do Reino;
- classe de serviço;
- identificador curto/rotativo;
- hint de transporte;
- fingerprint de chave quando realmente necessário.

## 12. Proximidade não é prova forte de localização

RSSI, descoberta BLE ou conectividade local podem indicar proximidade, mas são suscetíveis a variação e, dependendo do mecanismo, a relay/spoofing.

Portanto:

- P0: proximidade serve somente para UX e jogos de baixo risco.
- P1: incorporar múltiplas evidências.
- P2/C1: avaliar ranging autenticado.

Bluetooth SIG atualmente documenta recursos de presença/distance/direction e também Channel Sounding, mas a disponibilidade depende do hardware e da versão suportada. O CM5 de referência do P0 possui rádio documentado como Wi‑Fi 802.11ac e Bluetooth 5.0; portanto, não se deve presumir Channel Sounding no primeiro hardware.

## 13. Anti-cheat

O host é autoritativo.

Cliente envia intenção:

`move`, `shoot`, `trade`, `build`.

Host valida:

- posição plausível;
- cooldown;
- recursos;
- regras da experiência;
- ordem das ações.

O cliente nunca deve ser autoridade final para saldo, inventário ou vitória.

## 14. Segurança de software

P0:

- assinatura de pacotes;
- hashes;
- processos separados;
- permissões explícitas;
- seccomp quando disponível;
- diretório de dados dedicado;
- sem acesso direto ao banco do Reino.

C1:

- secure boot;
- measured boot;
- armazenamento cifrado;
- chave em hardware;
- atualização A/B assinada;
- rollback controlado;
- logs de integridade.

## 15. Modelo de ameaça

### Atacante A — visitante malicioso

Objetivo: entrar sem autorização.

Mitigação: capability + assinatura + sessão + revogação.

### Atacante B — nó comprometido

Objetivo: injetar estado falso.

Mitigação: host autoritativo + autenticação de nó + validação de comandos.

### Atacante C — interceptador

Objetivo: escutar/adulterar tráfego.

Mitigação: TLS 1.3/QUIC.

### Atacante D — replay

Objetivo: repetir um comando válido.

Mitigação: session_id + sequence + nonce + janela anti-replay.

### Atacante E — pacote malicioso

Objetivo: comprometer o Reino.

Mitigação: assinatura, sandbox, permissões, isolamento.

## 16. Claims de segurança

P0 NÃO deve afirmar “segurança militar”, “segurança absoluta” ou equivalentes.

Até auditoria independente, devem ser usadas formulações como:

> “usa primitivas criptográficas padronizadas e um modelo explícito de autenticação/autorização”.

## 17. Verificação futura

Antes de C1:

- fuzzing RNP;
- testes de propriedade dos parsers;
- análise formal do fluxo de capability;
- revisão de armazenamento de chaves;
- teste de downgrade;
- teste de relay malicioso;
- teste de partições de rede;
- pentest independente.
