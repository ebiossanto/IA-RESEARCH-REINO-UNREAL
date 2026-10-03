# REINO DIGITAL — Dossiê Executivo para Apresentação à empresa-alvo

**Versão:** 1.0  
**Data:** 01/10/2026  
**Classificação:** MATERIAL EXECUTIVO / VERSÃO NÃO CONFIDENCIAL

## 1. Título

# REINO DIGITAL
### Um mundo persistente de propriedade do jogador, com presença em dispositivos e território distribuído

## 2. Pitch de 30 segundos

> Imagine que o seu videogame não seja apenas o lugar onde você joga os seus jogos, mas o lugar onde existe o seu próprio mundo. Você instala experiências dentro desse mundo, convida amigos e controla suas fronteiras. Agora imagine que vários aparelhos próximos possam formar uma presença territorial desse mundo. O REINO DIGITAL transforma o dispositivo em uma espécie de nó pessoal de jogos: persistente, social, local, remoto e potencialmente distribuído.

## 3. O problema

As plataformas tradicionais organizam o usuário principalmente por:

- biblioteca de jogos;
- conta;
- servidor;
- lobby;
- sessão.

O REINO propõe uma unidade adicional:

> **o Reino persistente do usuário.**

Isso muda o relacionamento do jogador com a plataforma: ele deixa de ser apenas consumidor/visitante e passa a possuir um espaço persistente de experiências.

## 4. A solução

```text
             REINO DO JOGADOR
                    │
       ┌────────────┼─────────────┐
       │            │             │
     JOGOS       AMIGOS       TERRITÓRIO
       │            │             │
   experiências   convites       nós
                                  │
                         Wi‑Fi / LoRa / Internet
```

## 5. Demonstração proposta

### Cena 1

Usuário liga o dispositivo.

A tela mostra:

**MEU REINO**

### Cena 2

O usuário instala uma experiência:

**Arena-01**

### Cena 3

Outro aparelho detecta a presença do Reino.

### Cena 4

O proprietário concede acesso à Arena.

### Cena 5

Os dois jogadores entram.

### Cena 6

Um terceiro nó territorial aparece.

### Cena 7

O jogo continua pelo canal IP; o rádio de baixa taxa transporta apenas sinalização territorial/controle.

## 6. Por que isso pode ser interessante para a empresa-alvo

A empresa-alvo já combina hardware, loja digital, ferramentas de desenvolvedor e software de plataforma. A documentação oficial atual descreve uma família de hardware e ferramentas de desenvolvedor para desenvolvimento e publicação. Fontes: documentação de hardware e de ferramentas de desenvolvedor. 

O REINO poderia, conceitualmente, adicionar uma camada:

```text
plataforma
  ↓
linha de hardware da plataforma / SO da plataforma
  ↓
REINO
  ↓
Experiências
  ↓
Territórios
```

## 7. Diferencial técnico

O diferencial não é “um servidor privado”. O diferencial é a combinação de:

**Reino persistente + identidade do Reino + capabilities + nós + território + múltiplos bearers de rede.**

## 8. Arquitetura de transporte

O RNP foi desenhado para não ficar preso a um único rádio:

- QUIC/TLS para sessões IP;
- Wi‑Fi/Ethernet para gameplay;
- Wi‑Fi Direct/Aware para proximidade, quando disponível;
- LoRa/LoRaWAN para sinalização de baixa taxa e presença territorial.

Essa separação evita tentar transportar gameplay de alta taxa por LoRa.

## 9. Modelo de propriedade

O usuário possui o Reino lógico.

A empresa-alvo poderia operar uma plataforma de serviços em torno dele sem necessariamente substituir o conceito de propriedade do Reino.

## 10. Pedido à empresa-alvo

### Preferência

**Uma avaliação técnica financiada seguida de negociação de licença exclusiva no campo de videogames e da distribuição digital.**

Alternativas:

- acordo de desenvolvimento conjunto;
- aquisição de IP/projeto;
- aquisição de empresa;
- investimento estratégico.

## 11. O que está sendo oferecido

- arquitetura formalizada;
- especificação do RNP;
- modelo de identidade e autorização;
- modelo de malha territorial;
- perfil LoRa/LoRaWAN;
- especificação de hardware MVP;
- roadmap de implementação;
- possibilidade de protótipo funcional.

## 12. O que se busca

> **Uma oportunidade de avaliação técnica com o grupo correto da empresa-alvo e um caminho contratual para licenciamento, desenvolvimento conjunto ou aquisição.**

## 13. Frase de encerramento

> **A plataforma organiza os seus jogos. O REINO propõe organizar o mundo onde esses jogos acontecem.**
