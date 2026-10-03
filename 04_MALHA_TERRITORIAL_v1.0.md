# REINO DIGITAL — Malha Territorial v1.0

## 1. Objetivo

Transformar vários aparelhos em uma infraestrutura que permita ao Reino possuir presença física distribuída.

## 2. Conceito de nó

Um nó pode desempenhar um ou mais papéis:

- **HOST:** mantém estado autoritativo.
- **GATEWAY:** conecta clientes a outro nó.
- **RELAY:** encaminha tráfego.
- **CACHE:** armazena conteúdo replicado.
- **ZONE:** representa uma área física/lógica de presença.
- **EXECUTOR:** executa parte de uma experiência, apenas quando explicitamente autorizado.

P0 utiliza HOST + ZONE.  
P1 adiciona GATEWAY/RELAY/CACHE.  
P2 experimenta EXECUTOR.

## 3. Descoberta em três níveis

### D0 — Rede local

mDNS/UDP ou equivalente.

### D1 — Proximidade

BLE beacon ou Wi‑Fi P2P/Wi‑Fi Aware, dependendo da plataforma.

### D2 — Território distribuído

Descoberta por vizinhos já membros da malha.

Android documenta Wi‑Fi Direct P2P e service discovery sem Internet/ponto de acesso intermediário; isso é útil como adaptador de cliente, mas o RNP permanece independente da plataforma.

## 4. Separação de canais

```text
BLE / discovery
      ↓
identificar presença
      ↓
IP path
      ↓
QUIC/TLS
      ↓
RNP
```

BLE é preferência para descoberta/presença de baixo consumo; tráfego de jogo usa Wi‑Fi/Ethernet.

## 5. Zona

Cada nó declara capacidades territoriais:

```text
Zone {
  zone_id
  node_id
  visibility
  services[]
  presence_method
  confidence
  policy_ref
}
```

A zona não precisa armazenar latitude/longitude.

Exemplo:

```text
Nó 1 = ENTRADA
Nó 2 = ARENA
Nó 3 = CASTELO
```

## 6. Presença

A presença do jogador pode ser classificada:

`UNKNOWN < DISCOVERED < LOCAL_REACHABLE < NEARBY_CONFIRMED < RANGING_CONFIRMED`

Somente o último nível, quando existir suporte criptográfico adequado, deve ser considerado para regras sensíveis.

## 7. Topologia lógica

```mermaid
graph LR
    A[Nó Castelo] --- B[Nó Centro]
    B --- C[Nó Arena]
    B --- D[Nó Mercado]
    C --- E[Jogadores]
    A --- F[Jogadores]
```

O Reino é um grafo dinâmico:

`G_R(t) = (V,E)`.

## 8. Métrica de rota

Definir um custo preliminar:

`Cost(e) = α·RTT_norm + β·Loss_norm + γ·Hop_norm + δ·Load_norm`

com pesos calibráveis.

O menor custo não precisa significar menor distância física.

Para jogos, latência e estabilidade normalmente devem receber maior peso que número de saltos.

## 9. Rotas

P1: cada nó anuncia uma visão simplificada de rotas.  
P2: testar vetor de distância, link-state reduzido ou protocolo próprio.

A rota não deve permitir loop infinito. Usar:

- `hop_count`;
- TTL;
- `route_id`;
- expiração.

## 10. Entrada do jogador

Fluxo territorial:

```text
PLAYER
  ↓
discovery
  ↓
realm detected
  ↓
show public surface
  ↓
invite / public policy
  ↓
secure handshake
  ↓
capability check
  ↓
zone access
  ↓
experience session
```

## 11. Saída da zona

A perda de presença não revoga imediatamente a identidade.

Estados possíveis:

`IN_ZONE → EDGE → OUT_OF_ZONE → DISCONNECTED`

A experiência decide se:

- pausa;
- reduz permissões;
- migra para outra zona;
- termina sessão.

## 12. Falha de nó

Quando um nó cai:

1. heartbeat expira;
2. estado `DEGRADED`;
3. rotas são recalculadas;
4. serviços da zona são marcados indisponíveis;
5. clientes tentam caminho alternativo;
6. host registra evento.

## 13. Corredor territorial

Uma aplicação pode definir uma sequência:

`ZONE_A → ZONE_B → ZONE_C`.

Isso permite experiências baseadas em deslocamento sem usar mapa real.

Exemplo:

```text
Entrada → Floresta → Arena → Castelo
```

## 14. Território federado

Fase posterior:

```text
Reino A
   ↕
Portal
   ↕
Reino B
```

Um Reino não perde soberania porque abre uma federação. Cada Reino mantém sua própria autoridade.

O acesso entre Reinos é tratado como uma relação/capability entre administradores.

## 15. Segurança da malha

Nunca confiar em um nó apenas porque ele está fisicamente próximo.

Um nó precisa ser:

`discovered → paired → authenticated → authorized → active`.

Possível mecanismo P0 de pairing:

- botão físico;
- código curto exibido na tela;
- QR code temporário.

## 16. Limitação explicitamente aceita

Uma rede formada por aparelhos não significa que todos sejam simultaneamente bons repetidores de rádio. O P0/P1 precisa separar:

`topologia lógica do Reino` de `topologia física do rádio`.

Isso permite mudar Wi‑Fi Direct, infraestrutura AP, Ethernet, BLE ou outra tecnologia sem alterar o modelo do Reino.

## 17. Experimento central do P1

Três nós:

```text
N1 ─── N2 ─── N3
```

N1 = entrada.  
N2 = centro.  
N3 = arena.

Um jogador começa fora de N3, aproxima-se, descobre a arena e recebe acesso apenas à experiência pública da zona.

Durante a partida, N2 é desligado.

Esperado:

- N1 e N3 detectam a falha;
- rota alternativa, se existir, é testada;
- ou a sessão termina de modo controlado;
- nenhum estado administrativo é corrompido.

## 18. Extensão futura: nós móveis

Um nó pode ser portátil.

Isso permite territórios que se movem. A topologia passa a depender de tempo:

`G_R(t)`.

Essa é uma das possibilidades mais originais do conceito e deve ser pesquisada somente após o P1 estável.
