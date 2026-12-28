# Suporte fixo de microscópio digital para prateleira

![Suporte montado na prateleira, em verde-água e branco](imagens/hero.png)

Suporte rígido para microscópio digital USB com lente de ~Ø28 mm, preso na borda de uma prateleira acima da
bancada. Ele substitui o braço articulado do kit, que é bambo e ocupa espaço. O microscópio fica parado no
meio da bancada, e quem se mexe é a placa.

- **Grampo em C parafusado** na tábua, por cima e por baixo, sem furar a frente.
- **Foco por pinhão e cremalheira**, com ~9 cm de curso.
- **Lente alta por padrão** (~35 cm da bancada) para sobrar espaço para o ferro de solda e o soprador.
  Quando precisa chegar perto, é só girar o pinhão e descer até ~26 cm.
- **Gira ±90°** no pino para sair da frente quando não está em uso.
- **Montagem alternativa ~10 cm mais alta** com as mesmas peças: veja [Montagem alternativa](#montagem-alternativa-mais-alta).
- **Foco motorizado opcional**: motor de passo 28BYJ-48 + ESP32-S3, com 2 botões e jog pela serial. Veja
  [Foco motorizado](#foco-motorizado-opcional).
- **Paramétrico** no FreeCAD: mude a espessura da tábua ou a altura da lente e gere de novo.

> **Remix** do projeto de **Ujang Karnadi** ([Printables 1296491](https://www.printables.com/model/1296491)): o mecanismo de
> pinhão, cremalheira, anel e articulação é dele. O que é novo aqui: o grampo de prateleira com a
> articulação invertida, a bucha 50→28, a organização das peças por perfil de impressão e o foco
> motorizado (pinhão de peça única, espaçador do motor, caixa do controle e firmware).

## Alturas

<img src="imagens/lateral_alturas.png" alt="Vista lateral com as alturas da lente" width="560">

| Medida | Valor |
|---|---|
| Espessura da tábua | 18,6 mm |
| Bancada até a face de baixo da prateleira | 40 cm |
| Lente / lente + câmera | Ø27,9 × 105 mm / 148 mm |
| Ponta da lente acima da bancada | **~35 cm** (cremalheira em cima) a **~26 cm** (embaixo) |
| Topo da câmera, lente no ponto mais alto | 8 cm acima do topo da tábua |
| Centro da lente | 19 cm à frente da borda da tábua |

Se a sua prateleira ou o seu microscópio forem diferentes, veja [Para adaptar](#para-adaptar).

## Peças

A montagem manual tem 10 peças, 1 de cada; o foco motorizado é opcional. Elas ficam em [`imprimir/`](imprimir), separadas pelo perfil de resistência.
Cada pasta tem um `CONFIGURACAO.txt` com os ajustes do fatiador, e todos os STLs **já vêm na posição de
impressão**. O nome do arquivo começa com a cor.

![Peças separadas por perfil de impressão](imagens/pecas_por_perfil.png)

| Pasta | Perfil | Peças |
|---|---|---|
| [`1_maximo__6_paredes_40pct`](imprimir/1_maximo__6_paredes_40pct) | 6 paredes, 40% gyroid | pino, tampa do pino |
| [`2_estrutural__4_paredes_30pct`](imprimir/2_estrutural__4_paredes_30pct) | 4 paredes, 30% gyroid | grampo, caixa do pinhão, anel da lente, cremalheira, manípulo direito do pinhão |
| [`3_normal__3_paredes_20pct`](imprimir/3_normal__3_paredes_20pct) | 3 paredes, 15–20% | manípulo esquerdo do pinhão, manípulo do anel, bucha 50→28 |
| [`4_foco_motorizado`](imprimir/4_foco_motorizado) | opcional | pinhão de peça única para o motor, espaçador do motor |
| [`5_caixa_controle`](imprimir/5_caixa_controle) | opcional | caixa dos botões e das placas (corpo, tampa, 2 teclas) |

Na pasta 1 também tem a **tampa do pino deitada** (`BRANCO_tampa_do_pino_DEITADA.stl`): a rosca fica na
horizontal e não descasca na base. Use essa se a tampa em pé quebrar no aperto.

**Por que três perfis:**
- **Pino e tampa** seguram o peso pela rosca. Como a articulação é invertida, o peso puxa ao longo do eixo,
  que é a direção que separa as camadas, por isso elas saem quase maciças.
- **Estruturais** carregam o microscópio, levam o aperto ou têm dentes.
- **Normais** são só para pegar com a mão.

### Material e cores

<img src="imagens/cores_verde_agua_branco.png" alt="Combinação verde-água e branco" width="720">

- **ASA verde-água** (~230–245 g): grampo, caixa do pinhão, anel da lente.
- **ABS branco** (~120–130 g): todo o resto.

ABS, ASA ou PETG servem. **PLA não**: ele amolece por volta de 55–60 °C, e o suporte fica perto do ferro e
do ar quente.

### Dicas de impressão

- Use a impressora **fechada**, a ventoinha da peça desligada ou no mínimo, e a mesa a ~90–100 °C.
- Coloque **brim** de 5–8 mm no grampo, na caixa e no anel, e de 5 mm no pino.
- **Grampo**: imprime **sem suporte**. O bloco embaixo da articulação desce até a mesa, e o reforço em 45°
  entre a parede e a aba de cima sobe reto. O furo do pino é redondo com o topo achatado 0,5 mm (fica
  para cima na impressão) e também sai sem suporte; os furos dos parafusos são redondos e pequenos o
  bastante para não precisar.
- **Cremalheira**: imprima com camada de 0,12–0,16 mm para os dentes saírem lisos.
- **Pino e tampa**: use camada de 0,2 mm ou menos para a rosca.
- As folgas já foram pensadas para ABS e ASA: o furo da lente na bucha tem Ø28,3, a parte de fora
  Ø50,2 e o rasgo 3 mm, para fechar ~1 mm no diâmetro e apertar a lente.

## Ferragens

| Item | Qtd. | Onde |
|---|---|---|
| Parafuso de madeira cabeça chata 4,0 × 16 mm | 4 | grampo na tábua (2 por cima, 2 por baixo) |
| Parafuso Allen M3 × 8 mm | 3 | anel da lente na cremalheira |
| Inserto M3 de encaixe a quente (≈ Ø4,4 × 5,9 mm) | 3 | dentro da cremalheira |
| Parafuso M4 × 20 mm, Allen ou sextavado | 1 | colado dentro do manípulo do anel |

O M4 × 16 é curto demais e não alcança a bucha. Os parafusos de madeira de cima e os de baixo ficam
desencontrados para não se cruzarem dentro da tábua.

## Montagem

1. **Cremalheira e anel**: coloque os 3 insertos M3 na cremalheira com o ferro e prenda o anel com os
   3 parafusos M3 × 8.
2. **Manípulo do anel**: cole o M4 × 20 dentro do manípulo e rosqueie no anel.
3. **Pinhão**: passe a cremalheira pelo canal da caixa do pinhão e encaixe os dois manípulos pelo furo
   lateral da caixa, um de cada lado.
4. **Grampo na prateleira**: encaixe na borda, longe das mãos-francesas, faça furos-guia de 2,5–3 mm e
   aperte os 4 parafusos.
5. **Articulação invertida**: a caixa do pinhão fica **embaixo** do nó do grampo. Passe o pino **por cima**,
   atravessando o grampo e depois a caixa, e rosqueie a tampa **por baixo**. Apertar a tampa trava o giro.
6. **Microscópio**: com o manípulo do anel **solto**, coloque a bucha no anel com a aba para cima, passe a
   lente por dentro, apoie a câmera na aba e aperte o manípulo.
7. **Uso**: deixe a cremalheira toda em cima para trabalhar com espaço e desça a lente com o pinhão quando
   precisar de mais aumento.

> ⚠️ **Teste antes de confiar.** O peso do microscópio passa pela rosca impressa da tampa. A carga é
> pequena, mas nenhum teste de carga foi feito. Depois de montar, puxe o conjunto para baixo com a mão e
> confira a rosca antes de deixar o microscópio pendurado sobre a bancada.

## Montagem alternativa: mais alta

<img src="imagens/lateral_alturas_alternativa.png" alt="Vista lateral da montagem alternativa, com as alturas da lente" width="560">

Com as **mesmas peças**, sem imprimir nada novo, dá para montar o suporte ~10 cm mais alto: o **grampo vai
de cabeça para baixo** na tábua e a **caixa do pinhão também vira**, apoiada **em cima** do nó do grampo.

| | Montagem padrão | Alternativa |
|---|---|---|
| Ponta da lente acima da bancada | 35 → 26 cm | **46 → 37 cm** |
| Topo da câmera acima da tábua | 8 cm | 19 cm |
| Quanto desce abaixo da prateleira | ~1 cm | ~6 cm (grampo e tampa) |
| Giro do braço | ±90° | ±90° |
| Onde fica o peso | na rosca da tampa | **apoiado no nó do grampo** |

Ela é **mais firme**: o nó da caixa descansa sobre o nó do grampo, e a rosca da tampa praticamente não
carrega peso. Use se o seu microscópio focar bem mais longe da placa (o testado focou bem em todo o curso).

Como montar, de baixo para cima no pino:

1. **Grampo de cabeça para baixo**: a aba que seria a de cima fica embaixo da tábua. O nó da articulação
   fica **abaixo** da tábua e a parede sobe pela frente dela. Os parafusos são os mesmos.
2. **Caixa do pinhão virada**: o nó dela fica embaixo, **apoiado em cima** do nó do grampo, e o corpo sobe.
   Os manípulos do pinhão trocam de lado; o sentido de girar para subir e descer continua o mesmo.
3. **Pino e tampa como no padrão**: o pino entra **por cima**, cabeça para cima, atravessando a caixa e
   depois o grampo; a tampa rosqueia **por baixo** do grampo. A ordem dos dois nós na pilha é que muda.
4. **Cremalheira e anel não mudam**: a cremalheira continua engrenando no meio da caixa, com o mesmo
   curso, e o anel fica com a lente para baixo, como sempre.

Simulado no FreeCAD: nada encosta parado, e o braço gira de −90° a +90° com a lente em cima e embaixo.
Girar o braço ~90° para o lado traz a lente de 19 cm para ~3 cm à frente da borda da tábua, perto do meio de
uma bancada funda.

## Foco motorizado (opcional)

![Peças do foco motorizado e da caixa do controle](imagens/pecas_foco_motorizado.png)

Um motor de passo **28BYJ-48** (5 V) gira o pinhão, comandado por um **ESP32-S3** com a placa **ULN2003**.
Dois botões 8×8 com trava sobem e descem a lente, e pela serial dá para andar em passos de 0,02 a 10 mm
com as setas do teclado, como o jog de uma CNC. Desligado, a redução 1:64 do motor segura o microscópio.

| O quê | Onde |
|---|---|
| Pinhão de peça única + espaçador do motor | [`imprimir/4_foco_motorizado`](imprimir/4_foco_motorizado) |
| Caixa do controle (fica embaixo da prateleira, botões para a frente) | [`imprimir/5_caixa_controle`](imprimir/5_caixa_controle) |
| Firmware (PlatformIO), ligações e comandos | [`firmware`](firmware) |

- O **pinhão de peça única** substitui os dois manípulos do pinhão: o eixo em D do motor entra direto
  nele, sem acoplador e sem folga no meio. Ele tem duas folgas de furo (MEDIO e JUSTO).
- O **espaçador** fica entre a caixa do pinhão e o motor, centra o motor no eixo e serve de gabarito
  para furar os dois insertos na lateral da caixa.
- Compre um 28BYJ-48 de **5 V**: o de 12 V fica fraco no USB.

**O que aprendemos na montagem** (detalhes no `CONFIGURACAO.txt` da pasta 4):

- **Não aperte demais os parafusos do motor.** Apertados, eles tiram o motor do eixo do pinhão e ele perde
  força. Aperte só até o motor não girar.
- O pinhão passa **justo** no furo da caixa. Se agarrar, lixe de leve o munhão e as pontas dos dentes.
- Passe **graxa branca** (lítio) ou de silicone nos dentes e nas laterais da cremalheira.
- O dente do pinhão original é raso. Com o microscópio montado ele sobe bem, mas na descida às vezes
  **pula um dente**. Para foco de bancada ficou bom; não espere precisão de máquina.

## Para adaptar

Tudo fica em [`cad/`](cad):

| Arquivo | O que é |
|---|---|
| `Grampo_Microscopio.FCMacro` | macro paramétrico que gera o grampo e a bucha |
| `Suporte_Microscopio_Prateleira.FCStd` | montagem completa com referências (tábua, bancada, lente e câmera) |
| `Motor_Foco.FCMacro` | espaçador do motor (planilha **Parametros_Motor**) e o acoplador antigo de duas peças |
| `Pinhao_Motor.FCMacro` | pinhão de peça única (usa o `Motor_Foco` e o pinhão original da montagem) |
| `Caixa_Controle.FCMacro` | caixa do controle, tampa e teclas |
| `step/` | grampo, bucha, pinhão do motor, espaçador, caixa, tampa e tecla em STEP |
| `original/` | STEP do autor (VESA tipo A v2), de onde o macro recorta o nó da articulação |

Abra o macro no FreeCAD 1.x e rode. Ele cria a planilha **Parametros**. Edite os valores e rode de novo.
Os principais:

| Parâmetro | Padrão | Para que serve |
|---|---|---|
| `espessura_prateleira` | 18,6 | espessura da tábua (mm) |
| `folga_prateleira` | 0,6 | folga do C em volta da tábua |
| `camera_acima_tabua` | 80 | sobe ou desce toda a faixa de altura da lente |
| `distancia_bancada` | 400 | bancada até a face de baixo da prateleira |
| `lente_d` / `folga_lente` | 27,9 / 0,4 | diâmetro da lente e folga dentro da bucha |
| `largura_grampo` / `profundidade_abas` | 80 / 55 | tamanho do grampo |
| `reforco_45` | 25 | lado do reforço em 45° entre a parede e a aba (imprime sem suporte) |
| `bloco_articulacao` | 1 | 1 = bloco maciço da articulação até a mesa (sem suporte); 0 = articulação redonda |
| `parafuso_furo` / `parafuso_cabeca` | 4,5 / 9 | furo e escareado dos parafusos de madeira |

Depois de mudar, exporte o grampo e a bucha em STL e vire as peças na posição de impressão.

Os macros do motor e da caixa desenham, só para conferir, os modelos reais do motor, das placas e dos
botões. Esses modelos são de terceiros e **não vêm no repositório**; sem eles os macros funcionam e só
pulam a referência. Para ver o motor, baixe um STEP do 28BYJ-48 e salve em `cad/motor/28BYJ-48.step`.

## Créditos e licença

- Projeto original: **Ujang Karnadi**, *Adjustable digital microscope holder bracket*
  ([Printables 1293646](https://www.printables.com/model/1293646)) e *Adjustable Digital Microscope holder
  for vesa mount* ([Printables 1296491](https://www.printables.com/model/1296491)).
- Este remix segue a mesma licença:
  **[CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/deed.pt-br)**. Pode copiar, imprimir e
  modificar, desde que dê o crédito e **não use comercialmente**. Veja [LICENSE](LICENSE). O firmware
  segue a mesma licença.
