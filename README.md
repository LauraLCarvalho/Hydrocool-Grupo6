# 💧 Hydrocool
 
**Parada de ônibus adaptativa para o calor do Recife**
 
Projetos 1 · Grupo 06 · CESAR School · 2026.2
 
O Hydrocool é uma parada de ônibus que se refresca sozinha. Ela combina ventilação e névoa fina, mas só liga quando há passageiros esperando e quando o clima permite, para economizar água e energia.
 
Este repositório reúne o código e o guia para montar e executar o **protótipo em escala** do Hydrocool.
 
🌐 **Site do projeto:** [hydrocool-g6.github.io](https://hydrocool-g6.github.io)
 
---
 
## 🌡️ Como o Hydrocool funciona
 
No Recife, o calor e a umidade tornam a espera nas paradas desconfortável. Ventiladores e nebulizadores comuns funcionam sempre do mesmo jeito. Com o ar já úmido, a névoa não evapora: molha as pessoas e o chão e desperdiça água e energia.
 
O Hydrocool resolve isso decidindo sozinho como se refrescar, a partir de dois sensores:
 
- um **sensor ultrassônico (HC-SR04)**, que detecta se há alguém a até 1 metro da parada;
- um **sensor de temperatura e umidade (DHT22)**, que mede o clima.
 
### Os modos de funcionamento
 
| Situação | Ventoinhas | Névoa |
|---|:---:|:---:|
| 👥 Pessoa a até 100 cm · temperatura ≥ 21 °C · umidade ≤ 74% | ✅ Ligadas | ✅ Ligada |
| 👥 Pessoa a até 100 cm · temperatura ≥ 21 °C · umidade > 74% | ✅ Ligadas | ❌ Desligada |
| 👥 Pessoa a até 100 cm · temperatura < 21 °C | ❌ Desligadas | ❌ Desligada |
| 🚫 Ninguém a até 100 cm (modo de espera) | ❌ Desligadas | ❌ Desligada |
| ⚠️ Falha na leitura do DHT22 | ❌ Desligadas | ❌ Desligada |
 
> [!NOTE]
> A névoa só funciona quando o ar está seco o suficiente para ela evaporar. É a evaporação que resfria o ambiente. Com o ar úmido (acima de 74%), a névoa só molharia as pessoas, por isso o Hydrocool mantém apenas a ventilação.
 
---
 
## 🧩 Componentes
 
### Eletrônica
 
| Componente | Função |
|---|---|
| Arduino Uno (ou compatível) | Lê os sensores e decide o modo de funcionamento |
| Sensor de temperatura e umidade **DHT22** | Mede o clima na parada |
| Sensor ultrassônico **HC-SR04** | Mede a distância até a pessoa mais próxima |
| Coolers DC 5V (40 a 80 mm) | As ventoinhas que fazem a ventilação |
| 3 MOSFETs (canal N) | Dois ligam e desligam as ventoinhas, e um "aperta" o botão do nebulizador |
| Resistores | Ligação dos MOSFETs aos pinos do Arduino |
| Diodo (1N4007 ou 1N4148) | Protege o circuito contra picos dos motores |
| Módulo nebulizador ultrassônico (5V, tipo USB, com placa driver e 3 piezos) | Gera a névoa: os piezos vibram em ultrassom e transformam a água em névoa fina |
| Fonte de 5V separada | Alimenta o nebulizador (e os coolers, se forem maiores) |
| Caixa de acrílico com 3 furos | Reservatório de água. Cada furo encaixa um piezo |
| Protoboard e jumpers | Ligações do circuito |
 
### Estrutura (maquete)
 
- Base com grama sintética e calçada;
- Parada em MDF pintado: estrutura em azul-marinho, banco marrom e hastes cinza, com o teto imitando um painel solar;
- Módulo do Hydrocool: uma caixa de MDF com as ventoinhas na frente, que guarda a eletrônica e o nebulizador. No protótipo, ele fica apoiado na base, ao lado do banco, **sem ser colado na parada**, para que o público veja de perto como as ventoinhas e a névoa funcionam. No produto final, ele fica preso sob o teto;
- Reservatório de água, em cima do módulo: uma caixa de acrílico com 3 furos, um para cada piezo.
 
---
 
## 🔌 Montagem do circuito
 
### Pinos do Arduino
 
| Componente | Pino |
|---|:---:|
| Ventoinhas (grupo 1) | D3 |
| Ventoinhas (grupo 2) | D4 |
| Sensor ultrassônico · Trig | D7 |
| Sensor ultrassônico · Echo | D8 |
| Nebulizador (sinal de "clique" no botão) | D10 |
| Sensor DHT22 · Dados | D13 |
 
### Ligações
 
1. **Sensores:** ligue o DHT22 e o sensor ultrassônico ao 5V e ao GND do Arduino, e os pinos de sinal conforme a tabela acima.
2. **Ventoinhas:** ligue cada grupo de coolers a um MOSFET, controlado pelos pinos D3 e D4, com um diodo em paralelo com os motores para proteger o circuito.
3. **Nebulizador:** o módulo nebulizador tem um botão para ligar e desligar. O pino D10 controla um MOSFET ligado a esse botão e **simula o aperto**: o código envia 2 pulsos ("cliques") para ligar e 2 para desligar. Alimente o nebulizador pela **fonte de 5V separada**.
4. **GND comum:** conecte o GND da fonte separada ao GND do Arduino.
 
### Esquemático
 
![Esquemático do circuito do Hydrocool no Tinkercad](docs/esquematico.png)
 
O esquemático foi feito no Tinkercad. Os **pinos são os mesmos** da montagem real, mas algumas peças foram trocadas por equivalentes que existem no simulador:
 
| No Tinkercad | Na montagem real |
|---|---|
| Bateria CR2032 | Fonte de 5V separada |
| Mini protoboard com botão e 3 motores de vibração | Módulo nebulizador com o botão e os 3 piezos |
| Sensor TMP | Sensor DHT22 (temperatura e umidade) |
| MOSFETs genéricos (NMOS) | MOSFETs usados no protótipo |
| 2 motores amarelos | Ventoinhas (grupos 1 e 2) |
 
---
 
## ▶️ Como executar o protótipo
 
### 1. Prepare o computador
 
1. Instale a [Arduino IDE](https://www.arduino.cc/en/software).
2. Na Arduino IDE, abra **Ferramentas → Gerenciar Bibliotecas** e instale:
   - **DHT sensor library** (Adafruit), para o DHT22. Se a IDE perguntar, instale também as dependências;
   - **Ultrasonic** (Erick Simões), para o sensor HC-SR04.
 
### 2. Envie o código para a placa
 
1. Baixe ou clone este repositório:
 
```bash
git clone https://github.com/LauraLCarvalho/Hydrocool-Grupo6.git
```
 
2. Abra o arquivo `hydrocool.ino` na Arduino IDE.
3. Conecte o Arduino ao computador pelo cabo USB.
4. Em **Ferramentas**, selecione a placa (**Arduino Uno**) e a porta USB correta.
5. Clique em **Carregar (→)** e espere a mensagem "Carregamento concluído".
 
### 3. Ligue o Hydrocool
 
1. **Encha o reservatório** de água antes de ligar o sistema.
2. **Deixe o nebulizador desligado** antes de ligar o Arduino. O código começa considerando que a névoa está desligada.
3. Ligue a **fonte de 5V separada** e mantenha o Arduino alimentado (pelo USB ou por uma fonte).
4. Abra o **Monitor Serial** em **9600 baud** para acompanhar as leituras. A cada 2 segundos aparece uma linha como esta:
 
```
Distancia: 45 cm | Temperatura: 27.30 C | Umidade: 68.00 % | Ventilador: LIGADO | Nevoa: LIGADA
```
 
### 4. Teste os modos
 
1. **Parada vazia:** sem ninguém a até 1 metro do sensor, tudo fica desligado.
2. **Chegada de um passageiro:** aproxime a mão ou uma pessoa do sensor ultrassônico. Com 21 °C ou mais, as ventoinhas ligam.
3. **Névoa:** com a umidade em até 74%, a névoa liga junto com as ventoinhas. Acima disso, só as ventoinhas funcionam.
4. **Saída do passageiro:** afaste-se do sensor. O sistema volta ao modo de espera.
 
---
 
## ⚙️ Ajustando os limites
 
Os limites ficam no início do código, na seção `// Limites`:
 
| Constante | Valor atual | O que controla |
|---|:---:|---|
| `DIST_CM` | 100 | Distância máxima (em cm) para considerar que há alguém na parada |
| `TEMP_VENT` | 21.0 | Temperatura mínima (em °C) para ligar as ventoinhas |
| `TEMP_NEVOA` | 21.0 | Temperatura mínima (em °C) para ligar a névoa |
| `UMID_NEVOA` | 74.0 | Umidade máxima (em %) para a névoa ligar |
 
> [!TIP]
> Os limites de temperatura estão baixos (21 °C) para o protótipo funcionar em sala, inclusive com ar-condicionado. Em uma parada de verdade no Recife, faz sentido usar valores mais altos. Para testar a troca de modos sem esperar o clima mudar, respire perto do DHT22: a umidade sobe e a névoa desliga.
 
---
 
## 🔄 Do conceito ao protótipo
 
O protótipo é uma versão em escala, pensada para validar a lógica de funcionamento. Algumas partes do conceito foram simplificadas:
 
| No conceito | No protótipo |
|---|---|
| Reservatório que coleta água da chuva, com filtro | Reservatório de acrílico abastecido manualmente |
| Módulo preso sob o teto, sobre os passageiros | Módulo apoiado ao lado do banco, visível para o público |
| Bateria, futuramente com painel solar | Fonte de 5V e USB |
| Sensor de nível de água no reservatório | Verificação manual do nível de água |
| Parada em tamanho real | Maquete em MDF, acrílico e grama sintética |
 
> [!IMPORTANT]
> A lógica de decisão (presença + temperatura + umidade) é a mesma do conceito. O que muda é a escala e a fonte de água e de energia.
 
---
 
## ⚠️ Cuidados
 
- **Nunca deixe o nebulizador funcionar sem água.** Os piezos podem queimar. O protótipo não tem sensor de nível, então confira o reservatório antes de ligar.
- **Mantenha a água longe da eletrônica.** Arduino, protoboard e fontes devem ficar fora do alcance da névoa.
- **Use a fonte separada** para o nebulizador. Ele consome mais corrente do que o Arduino consegue fornecer.
- Desligue tudo da energia antes de mexer nas ligações.
 
---
 
## 📁 Estrutura do repositório
 
```
hydrocool/
├── hydrocool.ino      # código do Arduino
├── README.md          # este guia
├── TUTORIAL.md        # tutorial passo a passo para reproduzir o protótipo
├── ESQUEMATICO.md     # documentação técnica: pinos, ligações e lógica do circuito
└── docs/
    └── esquematico.png  # esquemático do circuito (Tinkercad)
```
 
---
 
## 👥 Equipe · Grupo 06
 
| Integrante | Curso |
|---|---|
| Júlia de Melo Lopes | Ciência da Computação |
| Marina Ferreira de Queiroga Cavendish | Ciência da Computação |
| Emily Soares Leite | Design |
| Breno Lima Marques Rocha | Design |
| Laura Lima de Carvalho | Ciência da Computação |
| João Victor de Oliveira Cavalcanti | Ciência da Computação |
| Rafael Góes Cavalcanti de Barros Lima | Ciência da Computação |
| Marcos Luiz Galdino Berto Alves | Ciência da Computação |
| Bernardo Maciel Dubeux | Ciência da Computação |
| Isaac Gabriel Correia | Ciência da Computação |
