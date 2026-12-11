# 🎓 Tutorial · Hydrocool
 
Seja muito bem-vindo ao tutorial oficial do **Hydrocool**! Este material foi feito de forma didática e acessível para que estudantes, professores, makers e qualquer pessoa interessada possam **entender, montar e usar** o protótipo da nossa parada de ônibus adaptativa, pensada para aliviar o calor de quem espera o ônibus no Recife.
 
Ao final deste tutorial, você terá uma maquete de parada que **liga as ventoinhas e a névoa sozinha**, só quando há passageiros e só quando o clima permite.
 
---
 
## 🧠 Antes de começar: a ideia em 1 minuto
 
Imagine uma parada de ônibus ao meio-dia no Recife. Faz calor, o ar está úmido e quase não venta. Um ventilador comum ajudaria, mas ficaria ligado mesmo com a parada vazia, gastando energia. Um nebulizador comum molharia as pessoas, porque, com o ar úmido, a névoa não evapora.
 
O Hydrocool **observa e decide**:
 
1. 👀 **Tem alguém esperando?** Um sensor ultrassônico mede se há alguém a até 1 metro.
2. 🌡️ **Como está o clima?** Um sensor mede a temperatura e a umidade do ar.
3. 🤔 **O que fazer?** O Arduino escolhe o melhor modo, a cada 2 segundos:
 
| Se… | Então… |
|---|---|
| Tem gente, está quente (21 °C ou mais) e o ar está seco (umidade até 74%) | 🌀 Ventoinhas + 💧 névoa |
| Tem gente, está quente, mas o ar está úmido (acima de 74%) | 🌀 Só ventoinhas |
| Tem gente, mas está frio (abaixo de 21 °C) | 😴 Tudo desligado |
| A parada está vazia | 😴 Modo de espera |
 
> [!NOTE]
> **Por que a umidade importa?** A névoa resfria o ar quando **evapora**. Se o ar já está cheio de umidade, a água não tem para onde ir: ela cai e molha tudo. Por isso, com o ar úmido, o Hydrocool usa só a ventilação.
 
---
 
## 🛠️ Pré-requisitos e materiais
 
Antes de começar a montagem, separe todos os componentes e prepare o software.
 
### 💻 Software necessário
 
- **Arduino IDE:** programa usado para escrever o código e enviá-lo para a placa. Download gratuito em [arduino.cc/en/software](https://www.arduino.cc/en/software).
- **Biblioteca DHT sensor library (Adafruit):** permite ler o sensor de temperatura e umidade.
- **Biblioteca Ultrasonic (Erick Simões):** permite ler o sensor ultrassônico em centímetros.
 
As duas bibliotecas são instaladas pela própria Arduino IDE (veja o Passo 5).
 
### 🔌 Componentes eletrônicos
 
- **1x Arduino Uno (ou compatível):** o "cérebro" da parada, que lê os sensores e toma as decisões.
- **1x Sensor de temperatura e umidade DHT22:** mede o clima.
- **1x Sensor ultrassônico HC-SR04:** mede a distância até a pessoa mais próxima para saber se há alguém esperando.
- **Coolers DC 5V (40 a 80 mm):** as ventoinhas.
- **3 MOSFETs (canal N):** funcionam como interruptores eletrônicos que o Arduino controla. Dois ligam as ventoinhas, e um "aperta" o botão do nebulizador.
- **Resistores:** para ligar os MOSFETs aos pinos do Arduino.
- **Diodo (1N4007 ou 1N4148):** protege o circuito dos picos de tensão que os motores geram ao desligar.
- **1x Módulo nebulizador ultrassônico (5V, tipo USB, com placa driver) e 3 piezos:** o **piezo** é um disquinho que vibra muito rápido, em ultrassom, e transforma a água em névoa fina. A placa driver faz os piezos vibrarem e tem um botão de ligar e desligar.
- **1x Fonte de 5V separada:** alimenta o nebulizador, que consome mais energia do que o Arduino consegue fornecer.
- **1x Protoboard e fios jumper:** para fazer as ligações sem solda.
- **1x Cabo USB:** para ligar o Arduino ao computador.
 
### 🏗️ Materiais da maquete
 
- **Placa de MDF:** para a base, os pilares, o banco e o teto da parada, e para a caixa do módulo do Hydrocool.
- **Tintas e rolinho:** azul, preta e branca (misturadas para chegar a um azul-marinho), marrom e cinza, para pintar as peças de MDF.
- **Grama sintética e uma faixa escura:** para o chão da parada e a calçada.
- **Caixa de acrílico com 3 furos:** o reservatório de água. Cada furo encaixa um piezo.
- **Cola quente:** para fixar as peças.
 
> [!TIP]
> Quer testar o formato do módulo antes de cortar o MDF? Uma caixa de papelão funciona bem: foi assim que fizemos o nosso protótipo não funcional, na Semana 9. Só o reservatório precisa ser de acrílico (ou de outro material que não vaze), porque vai guardar água.
 
---
 
## 🏗️ Passo a passo da montagem
 
### Passo 1: Pinte as peças de MDF
 
Corte as peças da parada (pilares, banco, teto e base) e pinte com o rolinho:
 
- **Parada:** azul-marinho. Nós chegamos a esse tom misturando tinta azul, preta e branca;
- **Banco:** marrom;
- **Hastes que seguram o teto:** cinza.
 
Espere secar completamente antes de colar.
 
> [!TIP]
> Duas camadas finas de tinta ficam melhores do que uma grossa. No nosso teto, desenhamos com tinta branca as linhas de um **painel solar**, que representa a ideia de, no futuro, alimentar a parada com energia do sol.
 
### Passo 2: Monte a estrutura da parada
 
1. Cole a grama sintética sobre a base e a faixa escura na frente, representando a calçada.
2. Fixe os pilares com cola quente, conferindo se estão retos.
3. Cole o banco entre os pilares.
4. Por último, cole o teto sobre os pilares.
 
### Passo 3: Monte o módulo do Hydrocool
 
O módulo é uma caixa de MDF que fica **ao lado do banco**, apoiada na base. Ele **não é colado na parada**.
 
> [!NOTE]
> Na parada de verdade, o módulo fica **preso sob o teto**, sobre os passageiros. No protótipo, deixamos o módulo ao lado do banco para que o público veja de perto como as ventoinhas e a névoa funcionam.
 
1. Monte a caixa de MDF do módulo.
2. Na parte da frente, faça os furos e fixe as **ventoinhas**.
3. Dentro da caixa, acomode o **Arduino**, a **protoboard** e a **placa do nebulizador**. Deixe espaço para os fios.
4. A parte de cima da caixa vai receber o **reservatório** (Passo 3.1).
 
> [!TIP]
> Como o módulo não é colado na parada, dá para tirá-lo do lugar para mexer na eletrônica ou encher o reservatório sem desmontar a maquete.
 
### Passo 3.1: Monte o reservatório
 
1. Faça **3 furos** na caixa de acrílico do reservatório, do tamanho dos piezos. O reservatório fica em cima do módulo.
2. Encaixe **um piezo em cada furo**, de modo que a face que vibra fique em contato com a água.
3. Confira se os encaixes estão bem vedados, para a água não vazar em cima da eletrônica.
4. Ligue os fios dos piezos à placa driver do nebulizador.
 
> [!TIP]
> Com 3 piezos, a névoa sai em três pontos ao mesmo tempo e se espalha melhor pela parada, junto com o vento das ventoinhas.
 
### Passo 4: Monte o circuito
 
Faça as ligações com o Arduino **desconectado** do computador e da energia. Use esta tabela como guia:
 
| Componente | Pino do Arduino |
|---|:---:|
| Ventoinhas (grupo 1) | D3 |
| Ventoinhas (grupo 2) | D4 |
| Sensor ultrassônico · Trig | D7 |
| Sensor ultrassônico · Echo | D8 |
| Nebulizador (sinal de "clique" no botão) | D10 |
| Sensor DHT22 · Dados | D13 |
 
1. **Barramentos:** na protoboard, crie uma linha de **5V** e uma de **GND** ligadas ao Arduino. Todos os componentes vão usar essas linhas.
2. **Sensor DHT22:** ligue o VCC no 5V, o GND no GND e o pino de dados no **D13**.
3. **Sensor ultrassônico:** ligue o VCC no 5V, o GND no GND, o **Trig no D7** e o **Echo no D8**.
4. **Ventoinhas:** ligue cada grupo de coolers a um **MOSFET**, controlado pelos pinos **D3 e D4**. O Arduino envia o sinal para o MOSFET, que liga ou desliga os coolers. Coloque um **diodo** em paralelo com cada grupo de coolers, com a faixa do diodo voltada para o lado positivo.
5. **Nebulizador:** ligue o terceiro **MOSFET** ao botão do módulo nebulizador e controle-o pelo **D10**. O MOSFET faz o papel do "dedo": quando o Arduino manda um pulso, é como se alguém apertasse o botão. Alimente o nebulizador pela **fonte de 5V separada**.
6. **GND comum:** ligue o GND da fonte separada ao GND do Arduino. Sem isso, o Arduino não consegue controlar o nebulizador.
 
Este é o esquemático do circuito, feito no Tinkercad:
 
![Esquemático do circuito do Hydrocool no Tinkercad](docs/esquematico.png)
 
> [!NOTE]
> O Tinkercad não tem todas as peças que usamos, então algumas aparecem trocadas por equivalentes do simulador. **Os pinos são exatamente os mesmos** da montagem real.
 
| No Tinkercad | Na montagem real |
|---|---|
| Bateria CR2032 | Fonte de 5V separada |
| Mini protoboard com botão e 3 motores de vibração | Módulo nebulizador com o botão e os 3 piezos |
| Sensor TMP | Sensor DHT22 (temperatura e umidade) |
| MOSFETs genéricos (NMOS) | MOSFETs usados no protótipo |
| 2 motores amarelos | Ventoinhas (grupos 1 e 2) |
 
### Passo 5: Programe o Arduino
 
1. Conecte o Arduino ao computador com o cabo USB.
2. Abra a Arduino IDE e vá em **Ferramentas → Gerenciar Bibliotecas**. Instale:
   - **DHT sensor library** (Adafruit). Se a IDE perguntar, instale também as dependências;
   - **Ultrasonic** (Erick Simões).
3. Abra o arquivo `hydrocool.ino` deste repositório.
4. Em **Ferramentas → Placa**, escolha **Arduino Uno**. Em **Ferramentas → Porta**, escolha a porta em que o Arduino aparece.
5. Clique em **Carregar (→)** e espere a mensagem **"Carregamento concluído"**.
 
### Passo 6: Junte tudo
 
1. Posicione o módulo na base, ao lado do banco, **sem colar na parada**, e organize os fios para que não apareçam na frente.
2. Posicione o **sensor ultrassônico** voltado para o banco, onde os passageiros esperam.
3. Posicione o **DHT22** perto do banco, mas **longe da névoa**, para a leitura não ser afetada pela água.
4. Encha o reservatório.
5. **Confira se o nebulizador está desligado** e só então ligue a fonte de 5V e o Arduino.
 
> [!IMPORTANT]
> O Arduino não "vê" se o nebulizador está ligado: ele só lembra quantas vezes apertou o botão. Por isso, o sistema sempre deve começar com o **nebulizador desligado**. Se começar ligado, o Hydrocool vai fazer tudo ao contrário: ligar a névoa quando deveria desligar.
 
---
 
## 🕹️ Como usar na prática
 
Com tudo ligado, o Hydrocool funciona sozinho e confere os sensores a cada 2 segundos. Faça estes testes para ver cada modo em ação:
 
### 😴 Teste 1: Parada vazia
 
1. Deixe livre a frente do sensor ultrassônico (ninguém a até 1 metro).
2. **Resultado esperado:** ventoinhas e névoa desligadas. A parada está em modo de espera, sem gastar água nem energia.
 
### 🌀 Teste 2: Chegou um passageiro
 
1. Coloque a mão (ou um bonequinho) a menos de 1 metro do sensor, perto do banco.
2. **Resultado esperado:** com 21 °C ou mais, as ventoinhas ligam. Se a umidade estiver em até 74%, a névoa também liga. Você vai ver o nebulizador receber dois "cliques".
 
### 💧 Teste 3: Ar úmido
 
1. Com alguém na frente do sensor, respire perto do DHT22 para a umidade passar de 74%.
2. **Resultado esperado:** a névoa desliga e só as ventoinhas continuam funcionando.
 
### 👋 Teste 4: O passageiro foi embora
 
1. Tire a mão da frente do sensor.
2. **Resultado esperado:** tudo desliga e o Hydrocool volta ao modo de espera.
 
> [!TIP]
> **Dica de teste:** abra o **Monitor Serial** da Arduino IDE (ícone de lupa, no canto superior direito) e escolha **9600 baud**. A cada 2 segundos aparece uma linha como esta:
>
> `Distancia: 45 cm | Temperatura: 27.30 C | Umidade: 68.00 % | Ventilador: LIGADO | Nevoa: LIGADA`
>
> Assim você entende **por que** o Hydrocool tomou cada decisão.
 
### ⚙️ Quer mudar o comportamento?
 
Os limites ficam no começo do código, na seção `// Limites`. Por exemplo, para as ventoinhas só ligarem com 28 °C ou mais, troque `TEMP_VENT = 21.0` por `TEMP_VENT = 28.0` e carregue o código de novo.
 
| Constante | Valor atual | O que controla |
|---|:---:|---|
| `DIST_CM` | 100 | Até que distância (em cm) conta como "tem alguém na parada" |
| `TEMP_VENT` | 21.0 | Temperatura mínima (em °C) para ligar as ventoinhas |
| `TEMP_NEVOA` | 21.0 | Temperatura mínima (em °C) para ligar a névoa |
| `UMID_NEVOA` | 74.0 | Umidade máxima (em %) para a névoa ligar |
 
---
 
## 🔧 Problemas comuns
 
| Problema | O que verificar |
|---|---|
| As ventoinhas nunca ligam | A temperatura está abaixo de 21 °C? O MOSFET está ligado do jeito certo? A pessoa está a menos de 100 cm do sensor? |
| O Monitor Serial mostra "Erro na leitura do sensor DHT22" | O pino de dados do DHT22 está no D13? Os fios de 5V e GND estão firmes? Enquanto houver erro, o código mantém tudo desligado, por segurança. |
| A névoa liga quando deveria desligar (e o contrário) | O nebulizador estava ligado quando o Arduino começou. Desligue tudo, deixe o nebulizador desligado e ligue de novo. |
| O nebulizador não liga | A fonte de 5V separada está ligada? O GND dela está ligado ao GND do Arduino? Tem água no reservatório? |
| A distância aparece como 0 | O Trig e o Echo estão trocados? Confira: Trig no D7 e Echo no D8. |
| O Arduino reinicia quando os motores ligam | Os motores estão puxando energia demais do Arduino. Alimente-os pela fonte separada. |
 
---
 
## ⚠️ Segurança
 
- **Nunca deixe o nebulizador funcionar sem água.** Os piezos podem queimar. O protótipo não tem sensor de nível, então confira o reservatório antes de ligar.
- **Água e eletrônica não combinam.** Mantenha o Arduino, a protoboard e as fontes longe da névoa e do reservatório.
- **Desligue tudo da energia** antes de mudar qualquer ligação.
- Cuidado com a **cola quente**: ela queima.
 
---
 
## 🔄 Do protótipo à parada de verdade
 
Este tutorial monta uma **maquete**, criada para validar a lógica do Hydrocool. Em uma parada de verdade, a ideia é:
 
- prender o **módulo sob o teto**, sobre os passageiros, em vez de deixá-lo ao lado do banco;
- usar um **reservatório que coleta água da chuva**, com filtro, em vez de abastecer à mão;
- ter um **sensor de nível de água**, para a névoa nunca funcionar com o reservatório vazio;
- alimentar o sistema com **bateria e painel solar**, em vez de fonte e USB;
- usar componentes **mais resistentes**, próprios para ficar ao ar livre;
- ajustar os limites ao clima do Recife, por exemplo ligando as ventoinhas só a partir de temperaturas mais altas.
 
> [!IMPORTANT]
> A lógica de decisão (presença + temperatura + umidade) é exatamente a mesma na maquete e na parada de verdade. O que muda é o tamanho dos componentes e de onde vêm a água e a energia.
 
---
 
Feito pelo **Grupo 06 · Projetos 1 · CESAR School · 2026.2**
