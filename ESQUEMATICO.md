# 🔌 Documentação Técnica e Esquemático de Conexões
 
Este documento apresenta as especificações técnicas, a lógica de funcionamento do hardware e o mapeamento de pinos do protótipo **Hydrocool**. Ele serve como guia detalhado para montagem, manutenção e evolução do circuito.
 
Para uma visão geral do projeto, veja o [README](README.md). Para o passo a passo de montagem da maquete, veja o [TUTORIAL](TUTORIAL.md).
 
---
 
## 🧠 Lógica de funcionamento do sistema
 
- **Processamento central:** a placa **Arduino Uno** é a unidade central de processamento. A cada 2 segundos, ela lê os sensores, decide o modo de funcionamento e atualiza as saídas.
- **Detecção de presença:** o sensor ultrassônico **HC-SR04** mede a distância até o objeto mais próximo. Se houver algo entre 1 e 100 cm, o sistema considera que há um passageiro na parada.
- **Leitura do clima:** o sensor **DHT22** mede a temperatura (°C) e a umidade relativa do ar (%). Esses valores definem se a parada deve ventilar, ventilar e nebulizar ou ficar desligada.
- **Acionamento das ventoinhas:** dois **MOSFETs de canal N** funcionam como interruptores eletrônicos. Cada um liga e desliga um grupo de ventoinhas, controlado pelos pinos D3 e D4. Um **diodo** em paralelo com cada grupo de motores protege o circuito contra os picos de tensão gerados quando os motores desligam.
- **Acionamento da névoa:** o módulo nebulizador tem um botão próprio de ligar e desligar. Um terceiro **MOSFET**, controlado pelo pino D10, fica ligado aos terminais desse botão e **simula o aperto**: cada pulso no D10 equivale a um "clique". O código envia **2 cliques para ligar** e **2 cliques para desligar** a névoa.
- **Segurança:** se a leitura do DHT22 falhar, o sistema desliga as ventoinhas e a névoa até a leitura voltar ao normal.
 
---
 
## 📊 Matriz de conexões (pinout)
 
A tabela abaixo mostra como cada componente se liga ao Arduino Uno e às linhas de alimentação da protoboard.
 
| Componente | Pino do componente | Conexão no Arduino / protoboard | Função principal |
|---|---|---|---|
| Sensor HC-SR04 | VCC | Linha de 5V | Alimentação do sensor |
| Sensor HC-SR04 | GND | Linha de GND | Aterramento |
| Sensor HC-SR04 | Trig | **D7** | Dispara o pulso ultrassônico |
| Sensor HC-SR04 | Echo | **D8** | Recebe o eco e mede a distância |
| Sensor DHT22 | VCC | Linha de 5V | Alimentação do sensor |
| Sensor DHT22 | Dados | **D13** | Leitura de temperatura e umidade |
| Sensor DHT22 | GND | Linha de GND | Aterramento |
| MOSFET 1 (ventoinhas, grupo 1) | Gate | **D3** (por um resistor) | Liga e desliga o grupo 1 de ventoinhas |
| MOSFET 2 (ventoinhas, grupo 2) | Gate | **D4** (por um resistor) | Liga e desliga o grupo 2 de ventoinhas |
| MOSFET 1 e 2 | Source | Linha de GND | Referência do interruptor |
| MOSFET 1 e 2 | Drain | Terminal negativo das ventoinhas | Fecha o circuito dos motores |
| Diodos (um por grupo) | Cátodo / ânodo | Em paralelo com as ventoinhas (cátodo no positivo) | Proteção contra picos dos motores |
| MOSFET 3 (névoa) | Gate | **D10** (por um resistor) | Recebe os pulsos de "clique" |
| MOSFET 3 (névoa) | Drain / Source | Terminais do botão do módulo nebulizador | "Aperta" o botão eletronicamente |
| Módulo nebulizador | Alimentação | Fonte de 5V separada | Faz os 3 piezos vibrarem |
| Fonte de 5V separada | GND | GND do Arduino (GND comum) | Mesma referência para todo o circuito |
 
> [!NOTE]
> Os resistores ligados ao gate dos MOSFETs limitam a corrente vinda dos pinos do Arduino. No esquemático, cada MOSFET também tem um resistor entre o gate e o GND, que mantém o MOSFET desligado enquanto o Arduino ainda está iniciando.
 
### Resumo dos pinos usados
 
| Pino | Tipo | Ligado a |
|:---:|---|---|
| D3 | Saída digital | MOSFET 1 · ventoinhas (grupo 1) |
| D4 | Saída digital | MOSFET 2 · ventoinhas (grupo 2) |
| D7 | Saída digital | HC-SR04 · Trig |
| D8 | Entrada digital | HC-SR04 · Echo |
| D10 | Saída digital | MOSFET 3 · botão do nebulizador |
| D13 | Entrada/saída digital | DHT22 · Dados |
 
---
 
## 🗺️ Diagrama do circuito
 
Para ver a disposição física dos componentes e dos jumpers na protoboard, use o diagrama abaixo, feito no Tinkercad:
 
![Esquemático geral do circuito do Hydrocool](circuitohydrocool.jpeg)
 
O Tinkercad não tem todas as peças usadas no protótipo, então algumas aparecem trocadas por equivalentes do simulador. **Os pinos são exatamente os mesmos** da montagem real:
 
| No Tinkercad | Na montagem real |
|---|---|
| Bateria CR2032 | Fonte de 5V separada |
| Mini protoboard com botão e 3 motores de vibração | Módulo nebulizador com o botão e os 3 piezos |
| Sensor TMP | Sensor DHT22 (temperatura e umidade) |
| MOSFETs genéricos (NMOS) | MOSFETs usados no protótipo |
| 2 motores amarelos | Ventoinhas (grupos 1 e 2) |
 
> [!IMPORTANT]
> O sensor TMP do Tinkercad mede só a temperatura. Na montagem real, o **DHT22** é essencial, porque a umidade é o que decide se a névoa pode ligar.
 
---
 
## ⚡ Alimentação
 
| Parte do circuito | Fonte |
|---|---|
| Arduino, HC-SR04 e DHT22 | USB do computador (ou fonte ligada ao Arduino) |
| Módulo nebulizador | Fonte de 5V separada |
| GND | Comum entre o Arduino e a fonte separada |
 
> [!WARNING]
> Não alimente o nebulizador pelo pino de 5V do Arduino. Ele consome mais corrente do que o Arduino consegue fornecer, o que pode reiniciar a placa ou danificá-la.
 
---
 
## 🔁 Fluxo lógico de operação
 
A cada ciclo de 2 segundos, o Arduino segue esta sequência:
 
1. **Lê os sensores:** distância (`d`), temperatura (`t`) e umidade (`u`).
2. **Confere o DHT22:** se a temperatura ou a umidade vier inválida, desliga tudo, avisa no Monitor Serial e espera o próximo ciclo.
3. **Detecta presença:** `pessoa = d > 0 e d ≤ 100 cm`.
4. **Decide as ventoinhas:** `ventilador = pessoa e t ≥ 21 °C`.
5. **Decide a névoa:** `névoa = pessoa e t ≥ 21 °C e u ≤ 74%`.
6. **Atualiza as ventoinhas:** D3 e D4 em nível alto (ligadas) ou baixo (desligadas).
7. **Atualiza a névoa:** só se o estado precisar mudar. Se a névoa deve ligar e está desligada, envia 2 cliques. Se deve desligar e está ligada, envia 2 cliques.
8. **Mostra as leituras** no Monitor Serial (9600 baud).
 
### Tabela verdade das saídas
 
| Presença (≤ 100 cm) | Temperatura ≥ 21 °C | Umidade ≤ 74% | D3 / D4 (ventoinhas) | Névoa |
|:---:|:---:|:---:|:---:|:---:|
| ❌ | qualquer | qualquer | LOW | Desligada |
| ✅ | ❌ | qualquer | LOW | Desligada |
| ✅ | ✅ | ❌ | HIGH | Desligada |
| ✅ | ✅ | ✅ | HIGH | Ligada |
 
### Temporização do "clique" na névoa
 
Cada clique é um pulso no pino D10:
 
| Etapa | Nível do D10 | Duração |
|---|:---:|:---:|
| Aperto do botão | HIGH | 150 ms |
| Intervalo entre cliques | LOW | 500 ms |
 
Assim, cada comando de ligar ou desligar (2 cliques) leva cerca de **1,3 segundo**.
 
> [!CAUTION]
> O Arduino não lê se o nebulizador está ligado: ele apenas **lembra** o último comando que enviou (variável `nevoaLigada`). Por isso, o sistema deve sempre ser iniciado com o **nebulizador desligado**. Se começar ligado, a lógica fica invertida até que o sistema seja reiniciado com o nebulizador desligado.
 
---
 
## ⚙️ Parâmetros ajustáveis
 
Os limites ficam no início do arquivo `hydrocool.ino`:
 
| Constante | Valor | Unidade | Função |
|---|:---:|:---:|---|
| `DIST_CM` | 100 | cm | Distância máxima para considerar presença |
| `TEMP_VENT` | 21.0 | °C | Temperatura mínima para ligar as ventoinhas |
| `TEMP_NEVOA` | 21.0 | °C | Temperatura mínima para ligar a névoa |
| `UMID_NEVOA` | 74.0 | % | Umidade máxima para a névoa ligar |
 
> [!NOTE]
> Se você usar pinos diferentes na sua montagem, altere os valores na seção `// Pinos` do código e atualize as tabelas deste documento.
