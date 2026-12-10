# 💧 Hydrocool
 
**Parada de ônibus adaptativa para o calor do Recife**
 
Projetos 1 · Grupo 06 · CESAR School · 2026.2
 
O Hydrocool é uma parada de ônibus que se refresca sozinha. Ela combina ventilação e névoa fina, mas só liga quando há passageiros esperando e quando o clima permite, para economizar água e energia.
 
Este repositório reúne o código e o guia para montar e executar o **protótipo em escala** do Hydrocool.
 
---
 
## 🌡️ Como o Hydrocool funciona
 
No Recife, o calor e a umidade tornam a espera nas paradas desconfortável. Ventiladores e nebulizadores comuns funcionam sempre do mesmo jeito. Com o ar já úmido, a névoa não evapora: molha as pessoas e o chão e desperdiça água e energia.
 
O Hydrocool resolve isso decidindo sozinho como se refrescar, a partir de dois sensores:
 
- um **sensor de presença**, que detecta se há passageiros na parada;
- um **sensor de temperatura e umidade**, que mede o clima.
 
### Os modos de funcionamento
 
| Situação | Ventoinhas | Névoa |
|---|:---:|:---:|
| 👥 Com passageiros · dia quente e seco | ✅ Ligadas | ✅ Ligada |
| 👥 Com passageiros · dia quente e muito úmido | ✅ Ligadas | ❌ Desligada |
| 👥 Com passageiros · dia frio ou chuvoso | ❌ Desligadas | ❌ Desligada |
| 🚫 Parada vazia | ❌ Desligadas (modo de espera) | ❌ Desligada |
 
> [!NOTE]
> A névoa só funciona quando o ar está seco o suficiente para ela evaporar. É a evaporação que resfria o ambiente. Com o ar saturado, a névoa só molharia as pessoas, por isso o Hydrocool mantém apenas a ventilação.
 
---
 
## 🧩 Componentes
 
### Eletrônica
 
| Componente | Função |
|---|---|
| Arduino Uno (ou compatível) | Lê os sensores e decide o modo de funcionamento |
| Sensor de temperatura e umidade (DHT11 ou DHT22) | Mede o clima na parada |
| Sensor de presença ultrassônico (HC-SR04) | Detecta passageiros esperando |
| 3 coolers DC 5V (40 a 80 mm) | As ventoinhas que fazem a ventilação |
| Transistor (2N2222 ou BC337) | Liga e desliga os coolers |
| Diodo (1N4007 ou 1N4148) | Protege o circuito contra picos dos motores |
| Módulo nebulizador ultrassônico (5V, tipo USB, com placa driver) | Gera a névoa |
| MOSFET IRLZ44N ou módulo relé 5V | Liga e desliga o nebulizador |
| Fonte de 5V separada | Alimenta o nebulizador (e os coolers, se forem maiores) |
| Sensor de nível de água | Impede que o nebulizador funcione sem água |
| Protoboard e jumpers | Ligações do circuito |
 
### Estrutura (maquete)
 
- Base com grama sintética e calçada;
- Parada em MDF pintado, com banco e teto com o desenho de um painel solar;
- Caixa de acrílico no teto, que abriga as ventoinhas, o nebulizador e o reservatório;
- Recipiente com tampa e feltro, usado como reservatório de água.
 
---
 
## 🔌 Montagem do circuito
 
1. **Sensores:** ligue o sensor de temperatura e umidade e o sensor ultrassônico ao Arduino (5V, GND e pinos de sinal).
2. **Ventoinhas:** ligue os coolers por meio do transistor, com o diodo em paralelo com os motores para proteger o circuito.
3. **Nebulizador:** ligue o módulo nebulizador por meio do MOSFET (ou do relé), alimentado pela **fonte de 5V separada**.
4. **Sensor de nível:** posicione o sensor dentro do reservatório e ligue-o ao Arduino.
5. **GND comum:** conecte o GND da fonte separada ao GND do Arduino.
 
> [!IMPORTANT]
> **A preencher:** tabela de pinos (qual componente vai em qual pino do Arduino) e imagem do esquemático do circuito, conforme a montagem final do grupo.
 
---
 
## ▶️ Como executar o protótipo
 
### 1. Prepare o computador
 
1. Instale a [Arduino IDE](https://www.arduino.cc/en/software).
2. Na Arduino IDE, abra **Ferramentas → Gerenciar Bibliotecas** e instale a biblioteca **DHT sensor library** (Adafruit), usada pelo sensor de temperatura e umidade.
 
### 2. Envie o código para a placa
 
1. Baixe ou clone este repositório:
   ```bash
   git clone <link-do-repositorio>
   ```
2. Abra o arquivo do código (`.ino`) na Arduino IDE.
3. Conecte o Arduino ao computador pelo cabo USB.
4. Em **Ferramentas**, selecione a placa (**Arduino Uno**) e a porta USB correta.
5. Clique em **Carregar (→)** e espere a mensagem "Carregamento concluído".
 
### 3. Ligue o Hydrocool
 
1. **Encha o reservatório** de água antes de ligar o nebulizador.
2. Ligue a **fonte de 5V separada** e mantenha o Arduino alimentado (pelo USB ou por uma fonte).
3. Abra o **Monitor Serial** (115200 ou 9600 baud, conforme o código) para acompanhar as leituras dos sensores.
 
### 4. Teste os modos
 
1. **Parada vazia:** sem ninguém na frente do sensor, tudo deve ficar desligado.
2. **Chegada de um passageiro:** aproxime a mão ou uma pessoa do sensor de presença. As ventoinhas devem ligar.
3. **Névoa:** com o ar seco, a névoa liga junto com as ventoinhas. Com o ar muito úmido, apenas as ventoinhas funcionam.
4. **Saída do passageiro:** afaste-se do sensor. O sistema volta ao modo de espera.
 
> [!TIP]
> Para testar a troca entre os modos sem esperar o clima mudar, ajuste no código os limites de temperatura e umidade e a distância que conta como "passageiro presente". Também dá para usar a respiração ou um secador de cabelo perto do sensor de temperatura e umidade.
 
---
 
## 🔄 Do conceito ao protótipo
 
O protótipo é uma versão em escala, pensada para validar a lógica de funcionamento. Algumas partes do conceito foram simplificadas:
 
| No conceito | No protótipo |
|---|---|
| Reservatório que coleta água da chuva, com filtro | Recipiente abastecido manualmente |
| Bateria, futuramente com painel solar | Fonte de 5V e USB |
| Parada em tamanho real | Maquete em MDF, acrílico e grama sintética |
 
> [!IMPORTANT]
> A lógica de decisão (presença + temperatura + umidade) é a mesma do conceito. O que muda é a escala e a fonte de água e de energia.
 
---
 
## ⚠️ Cuidados
 
- **Nunca ligue o nebulizador sem água.** O disco ultrassônico pode queimar. O sensor de nível existe para evitar isso.
- **Mantenha a água longe da eletrônica.** Arduino, protoboard e fontes devem ficar fora do alcance da névoa.
- **Use a fonte separada** para o nebulizador. Ele consome mais corrente do que o Arduino consegue fornecer.
- Desligue tudo da energia antes de mexer nas ligações.
 
---
 
## 📁 Estrutura do repositório
 
```
hydrocool/
├── hydrocool.ino      # código do Arduino
├── README.md          # este guia
└── docs/              # esquemático e fotos do protótipo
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
