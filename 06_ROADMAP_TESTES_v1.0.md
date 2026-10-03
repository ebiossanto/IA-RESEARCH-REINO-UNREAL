# REINO DIGITAL — Roadmap e Testes v1.0

## 1. Roadmap geral

### Sprint 0 — Fundação

Entregáveis:

- monorepo;
- build reproduzível;
- RealmID;
- logging;
- configuração;
- CI básico.

### Sprint 1 — Reino local

Implementar:

- CreateRealm;
- RealmManifest;
- SQLite;
- snapshot;
- journal;
- launcher.

Aceitação: desligar e restaurar sem perda.

### Sprint 2 — Identidade

Implementar:

- OwnerKey;
- PlayerKey;
- assinatura Ed25519;
- Invite Token;
- revogação.

Aceitação: convite válido entra; convite expirado/revogado falha.

### Sprint 3 — RNP

Implementar:

- HELLO;
- CHALLENGE;
- AUTH;
- AUTHZ;
- SESSION;
- PING/PONG;
- ERROR.

Aceitação: dois clientes conectam de modo autenticado.

### Sprint 4 — Primeiro jogo

Criar `Arena-01`.

Requisitos:

- 2 jogadores;
- host autoritativo;
- score persistido;
- reconexão;
- snapshot.

### Sprint 5 — Descoberta local

Adicionar:

- UDP discovery;
- beacon BLE opcional;
- UI “Reino encontrado”.

### Sprint 6 — Remoto

Adicionar relay opcional.

Teste:

`jogador B em outra rede → Realm Host A`.

### Sprint 7 — Nó territorial

Adicionar Node Manager.

3 nós:

`N1 — N2 — N3`.

### Sprint 8 — Território

Adicionar:

- zone_id;
- presence state;
- zone policy;
- zone event.

### Sprint 9 — Falhas

Injectar:

- perda de rede;
- processo morto;
- nó desligado;
- packet loss;
- latência;
- disco cheio.

### Sprint 10 — Segurança

- fuzzing RNP;
- revisão de permissões;
- logs de auditoria;
- teste de replay;
- teste de downgrade.

## 2. Testes críticos

### T01 — Persistência

**Entrada:** Reino + score.  
**Falha provocada:** power cycle.  
**Esperado:** score recuperado.

### T02 — Expiração

**Entrada:** capability com TTL curto.  
**Esperado:** após expiração, sessão não ganha novos scopes.

### T03 — Revogação

Revogar jogador durante sessão.

Esperado: próxima operação protegida falha e sessão é encerrada/suspensa conforme política.

### T04 — Replay

Reenviar `COMMAND` antigo.

Esperado: `E_REPLAY`.

### T05 — Pacote alterado

Modificar asset.

Esperado: hash/signature mismatch.

### T06 — Jogo comprometido

Processo tentar ler `/realm/state/realm.sqlite`.

Esperado: acesso negado.

### T07 — Nó inválido

Nó apresenta chave não autorizada.

Esperado: `E_UNAUTHORIZED`.

### T08 — Host reinicia

Esperado: recovery por snapshot + journal.

### T09 — Rede instável

Perda de 5–20% de pacotes simulada.

Esperado: degradação controlada, sem corromper estado.

### T10 — Multi-hop

Desligar link direto A–C e manter A–B–C.

Esperado: rota via B, se protocolo estiver implementado.

## 3. Testes de desempenho

| Métrica | Meta inicial P0 | Observação |
|---|---:|---|
| descoberta LAN | < 2 s | meta de engenharia |
| handshake local | < 500 ms | medir p50/p95 |
| RTT local | < 20 ms | depende da rede |
| recovery host | < 5 s | com estado pequeno |
| reconnect client | < 5 s | sem perda crítica |
| CPU host idle | < 15% | referência, medir |

Metas não são promessas de desempenho do hardware final; são alvos de engenharia para orientar o P0.

## 4. Regressão

Cada release deve executar automaticamente:

- testes unitários;
- schema tests;
- parser fuzz smoke;
- capability tests;
- persistence recovery;
- RNP integration tests.

## 5. Ferramentas de laboratório

- Git;
- Docker/Podman para simular nós;
- tc/netem para latência/perda;
- iperf3;
- Wireshark;
- perf;
- stress-ng;
- SQLite CLI;
- ferramentas de teste QUIC.

## 6. Estrutura sugerida do repositório

```text
reino/
  docs/
  crates/
    realm-core/
    realm-state/
    realm-identity/
    realm-policy/
    rnp/
    realm-host/
    realm-node/
    realm-discovery/
  client/
  experiences/
    arena-01/
  tools/
  tests/
  hardware/
  scripts/
```

## 7. Definição de pronto — P0

P0 está pronto quando todos os itens abaixo forem verdadeiros:

- Reino criado localmente;
- manifesto persistente;
- experiência assinada instalada;
- jogador convidado;
- autenticação concluída;
- dois jogadores na mesma partida;
- estado autoritativo;
- snapshot + journal funcionando;
- reinício sem perda;
- logs correlacionáveis;
- testes T01–T08 passando.

## 8. Definição de pronto — P1

Além de P0:

- ≥3 nós;
- discovery por proximidade;
- zone_id;
- policy territorial;
- falha de nó tratada;
- rota alternativa ou encerramento controlado;
- testes T09–T10.

## 9. Backlog de pesquisa posterior

- ranging seguro;
- mobilidade de nós;
- replicação de estado;
- federação Reino-Reino;
- executores remotos;
- content distribution entre nós;
- edge rendering;
- anti-cheat distribuído;
- economia territorial;
- experiências sem Internet.

## 10. Primeiro artefato de software

Nome sugerido:

`Arena-01`

Mecânica deliberadamente pequena:

- uma arena;
- dois jogadores;
- movimentação;
- objetivo simples;
- estado final persistido;
- convite necessário para entrar.

Esse jogo não é o produto final. É um **teste integrado da plataforma**.
