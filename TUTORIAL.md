# 🎓 Tutorial · Hydrocool
 
Seja muito bem-vindo ao tutorial oficial do **Hydrocool**! Este material foi feito de forma didática e acessível para que estudantes, professores, makers e qualquer pessoa interessada possam **entender, montar e usar** o protótipo da nossa parada de ônibus adaptativa, pensada para aliviar o calor de quem espera o ônibus no Recife.
 
Ao final deste tutorial, você terá uma maquete de parada que **liga as ventoinhas e a névoa sozinha**, só quando há passageiros e só quando o clima permite.
 
---
 
## 🧠 Antes de começar: a ideia em 1 minuto
 
Imagine uma parada de ônibus ao meio-dia no Recife. Faz calor, o ar está úmido e quase não venta. Um ventilador comum ajudaria, mas ficaria ligado mesmo com a parada vazia, gastando energia. Um nebulizador comum molharia as pessoas, porque, com o ar úmido, a névoa não evapora.
 
O Hydrocool **observa e decide**:
 
1. 👀 **Tem alguém esperando?** Um sensor de presença responde.
2. 🌡️ **Como está o clima?** Um sensor mede a temperatura e a umidade do ar.
3. 🤔 **O que fazer?** O Arduino escolhe o melhor modo:
 
| Se… | Então… |
|---|---|
| Tem gente, está quente e o ar está seco | 🌀 Ventoinhas + 💧 névoa |
| Tem gente, está quente, mas o ar está úmido | 🌀 Só ventoinhas |
| Tem gente, mas está frio ou chovendo | 😴 Tudo desligado |
| A parada está vazia | 😴 Modo de espera |
 
> [!NOTE]
> **Por que a umidade importa?** A névoa resfria o ar quando **evapora**. Se o ar já está cheio de umidade, a água não tem para onde ir: ela cai e molha tudo. Por isso, com o ar úmido, o Hydrocool usa só a ventilação.
 
---
 
## 🛠️ Pré-requisitos e materiais
 
Antes de começar a montagem, separe todos os componentes e prepare o software.
 
### 💻 Software necessário
 
- **Arduino IDE:** programa usado para escrever o código e enviá-lo para a placa. Download gratuito em [arduino.cc/en/software](https://www.arduino.cc/en/software).
- **Biblioteca DHT sensor library (Adafruit):** permite ler o sensor de temperatura e umidade. É instalada pela própria Arduino IDE (veja o Passo 5).
 
### 🔌 Componentes eletrônicos
 
- **1x Arduino Uno (ou compatível):** o "cérebro" da parada, que lê os sensores e toma as decisões.
- **1x Sensor de temperatura e umidade (DHT11 ou DHT22):** mede o clima. O DHT22 é mais preciso.
- **1x Sensor de presença ultrassônico (HC-SR04):** mede a distância até a pessoa mais próxima para saber se há alguém esperando.
- **3x Coolers DC 5V (40 a 80 mm):** as ventoinhas.
- **1x Transistor (2N2222 ou BC337):** funciona como um interruptor que o Arduino controla para ligar os coolers.
- **1x Diodo (1N4007 ou 1N4148):** protege o circuito dos picos de tensão que os motores geram ao desligar.
- **1x Módulo nebulizador ultrassônico (5V, tipo USB, com placa driver):** transforma a água em névoa fina.
- **1x MOSFET IRLZ44N ou módulo relé 5V:** o interruptor que liga e desliga o nebulizador.
- **1x Fonte de 5V separada:** alimenta o nebulizador, que consome mais energia do que o Arduino consegue fornecer.
- **1x Sensor de nível de água:** avisa quando o reservatório está vazio.
- **1x Protoboard e fios jumper:** para fazer as ligações sem solda.
- **1x Cabo USB:** para ligar o Arduino ao computador.
 
### 🏗️ Materiais da maquete
 
- **Placa de MDF:** para a base, os pilares, o banco e o teto da parada.
- **Tintas e rolinho:** azul, preta e branca (misturadas para chegar a um azul-marinho), marrom e cinza, para pintar as peças de MDF.
- **Grama sintética e uma faixa escura:** para o chão da parada e a calçada.
- **Placa de acrílico transparente:** para a caixa que fica no teto e guarda as ventoinhas e o nebulizador.
- **Recipiente com tampa e feltro:** o reservatório de água.
- **Cola quente:** para fixar as peças.
 
> [!TIP]
> Não tem acrílico? Para um primeiro teste, uma caixa de papelão funciona bem: foi assim que fizemos o nosso protótipo não funcional, na Semana 9.
 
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
 
### Passo 3: Monte a caixa do teto
 
Monte a caixa de acrílico que vai ficar presa embaixo do teto. Ela guarda as **três ventoinhas**, lado a lado e viradas para baixo, e o **nebulizador**. Deixe espaço para os fios passarem até o Arduino.
 
### Passo 4: Monte o circuito
 
Faça as ligações com o Arduino **desconectado** do computador e da energia.
 
1. **Barramentos:** na protoboard, crie uma linha de **5V** e uma de **GND** ligadas ao Arduino. Todos os componentes vão usar essas linhas.
2. **Sensor de temperatura e umidade:** ligue o VCC no 5V, o GND no GND e o pino de dados em um pino digital do Arduino.
3. **Sensor ultrassônico:** ligue o VCC no 5V, o GND no GND e os pinos **Trig** e **Echo** em dois pinos digitais.
4. **Ventoinhas:** ligue os coolers por meio do **transistor**. O Arduino envia o sinal para a base do transistor, que liga ou desliga os coolers. Coloque o **diodo** em paralelo com os coolers, com a faixa do diodo voltada para o lado positivo.
5. **Nebulizador:** ligue o módulo nebulizador por meio do **MOSFET** (ou do relé), alimentado pela **fonte de 5V separada**.
6. **Sensor de nível:** coloque o sensor dentro do reservatório e ligue o sinal a um pino do Arduino.
7. **GND comum:** ligue o GND da fonte separada ao GND do Arduino. Sem isso, o Arduino não consegue controlar o nebulizador.
 
> [!IMPORTANT]
> **A preencher:** tabela com o pino do Arduino usado por cada componente e a imagem do esquemático, conforme a montagem final do grupo.
 
### Passo 5: Programe o Arduino
 
1. Conecte o Arduino ao computador com o cabo USB.
2. Abra a Arduino IDE e vá em **Ferramentas → Gerenciar Bibliotecas**. Procure por **DHT sensor library** (Adafruit) e clique em **Instalar**. Se a IDE perguntar, instale também as dependências.
3. Abra o código do Hydrocool (arquivo `.ino` deste repositório).
4. Em **Ferramentas → Placa**, escolha **Arduino Uno**. Em **Ferramentas → Porta**, escolha a porta em que o Arduino aparece.
5. Clique em **Carregar (→)** e espere a mensagem **"Carregamento concluído"**.
 
### Passo 6: Junte tudo
 
1. Fixe a caixa do teto na parada e organize os fios para que não apareçam na frente.
2. Posicione o **sensor ultrassônico** voltado para o banco, onde os passageiros esperam.
3. Posicione o **sensor de temperatura e umidade** perto do banco, mas **longe da névoa**, para a leitura não ser afetada pela água.
4. Encha o reservatório e ligue a fonte de 5V.
 
---
 
## 🕹️ Como usar na prática
 
Com tudo ligado, o Hydrocool funciona sozinho. Faça estes testes para ver cada modo em ação:
 
### 😴 Teste 1: Parada vazia
 
1. Deixe a frente do sensor ultrassônico livre.
2. **Resultado esperado:** ventoinhas e névoa desligadas. A parada está em modo de espera, sem gastar água nem energia.
 
### 🌀 Teste 2: Chegou um passageiro
 
1. Coloque a mão (ou um bonequinho) na frente do sensor, perto do banco.
2. **Resultado esperado:** as ventoinhas ligam. Se o ar estiver seco, a névoa também liga.
 
### 💧 Teste 3: Ar úmido
 
1. Com alguém na frente do sensor, aumente a umidade perto do sensor de temperatura e umidade, por exemplo respirando perto dele.
2. **Resultado esperado:** a névoa desliga e só as ventoinhas continuam funcionando.
 
### 👋 Teste 4: O passageiro foi embora
 
1. Tire a mão da frente do sensor.
2. **Resultado esperado:** tudo desliga e o Hydrocool volta ao modo de espera.
 
> [!TIP]
> **Dica de teste:** abra o **Monitor Serial** da Arduino IDE (ícone de lupa, no canto superior direito) para ver, em tempo real, a distância medida, a temperatura, a umidade e o modo escolhido. Assim você entende **por que** o Hydrocool tomou cada decisão.
 
---
 
## 🔧 Problemas comuns
 
| Problema | O que verificar |
|---|---|
| As ventoinhas nunca ligam | O transistor está ligado do jeito certo? A distância de "presença" no código não está pequena demais? |
| O Monitor Serial mostra "nan" na temperatura | O pino de dados do DHT está no pino certo? O tipo do sensor (DHT11 ou DHT22) no código é o mesmo do que você está usando? |
| O nebulizador não liga | A fonte de 5V separada está ligada? O GND dela está ligado ao GND do Arduino? Tem água no reservatório? |
| O Arduino reinicia quando os motores ligam | Os motores estão puxando energia demais do Arduino. Alimente-os pela fonte separada. |
| A névoa molha tudo | O sensor de temperatura e umidade pode estar perto demais da névoa. Afaste-o. |
 
---
 
## ⚠️ Segurança
 
- **Nunca ligue o nebulizador sem água.** O disco ultrassônico pode queimar.
- **Água e eletrônica não combinam.** Mantenha o Arduino, a protoboard e as fontes longe da névoa e do reservatório.
- **Desligue tudo da energia** antes de mudar qualquer ligação.
- Cuidado com a **cola quente**: ela queima.
 
---
 
## 🔄 Do protótipo à parada de verdade
 
Este tutorial monta uma **maquete**, criada para validar a lógica do Hydrocool. Em uma parada de verdade, a ideia é:
 
- usar um **reservatório que coleta água da chuva**, com filtro, em vez de abastecer à mão;
- alimentar o sistema com **bateria e painel solar**, em vez de fonte e USB;
- usar componentes **mais resistentes**, próprios para ficar ao ar livre.
 
> [!IMPORTANT]
> A lógica de decisão (presença + temperatura + umidade) é exatamente a mesma na maquete e na parada de verdade. O que muda é o tamanho dos componentes e de onde vêm a água e a energia.
 
---
 
Feito pelo **Grupo 06 · Projetos 1 · CESAR School · 2026.2**
