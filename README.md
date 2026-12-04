# Projeto Sistema de Monitoramento de Bibliotecas

Disciplina: Internet das Coisas - Profª Salete Farias

Aluno: Laertty Lima

Autora: Kaillane Martins

## Autorização

Este projeto é um fork do [repositório original](https://github.com/kaillanecmartins/monitoramento_de_bibliotecas). As alterações foram feitas com as devidas permissões da autora.
- **Data**: 16/10/2026
- **Canal de contato:** Whatsapp

## Descrição do Sistema

O sistema realiza o monitoramento em tempo real da ocupação das mesas e das condições ambientais da biblioteca.

As informações coletadas são exibidas em um dashboard central, que apresenta um mapa de ocupação dos espaços e indicadores de conforto, como temperatura, umidade e nível de ruído.

Além disso, o sistema pode executar ações automáticas, como:

- Acionar LEDs indicadores nas mesas para informar o estado de ocupação ou alertar sobre excesso de ruído;
- Identificar possíveis casos de reservas fantasmas;
- Enviar notificações para a equipe responsável quando forem detectadas condições ambientais que possam comprometer a conservação do acervo.

## Problema

Durante os horários de pico, estudantes enfrentam dificuldades para encontrar mesas ou cabines disponíveis para estudo. Além disso, é comum a ocorrência de **"reservas fantasmas"**, situação em que objetos pessoais são deixados em uma mesa para simular ocupação, impedindo que outros usuários utilizem o espaço.

Como benefício adicional, o sistema também busca melhorar a experiência dos usuários por meio do monitoramento das condições ambientais da biblioteca, identificando níveis excessivos de ruído e condições inadequadas de temperatura e umidade. O controle desses fatores contribui tanto para o conforto dos estudantes quanto para a preservação do acervo físico, especialmente dos livros, que podem ser danificados pela umidade excessiva.

## Fluxo de Dados

1. Os sensores coletam informações sobre presença, ocupação e condições ambientais.
2. O ESP32 processa os dados recebidos, filtrando leituras inconsistentes e validando a ocupação dos espaços.
3. Caso seja detectado peso ou objetos sem a presença de uma pessoa, o sistema identifica uma possível reserva fantasma.
4. O sistema atualiza os LEDs locais para indicar o estado da mesa ou cabine.
5. As informações processadas são publicadas via MQTT e enviadas ao dashboard central para visualização em tempo real.

## Lista de Componentes

- ESP32
- 2 Sensores de movimento PIR
- 4 LEDs indicadores (2 LEDS verdes e 2 LEDS vermelhos)
- Sensor DHT11 (temperatura e umidade)
- Sensor KY-037 (som e ruído)

## Implementações Realizadas

Atualmente, o sistema possui as seguintes funcionalidades implementadas:

- Detecção de presença utilizando sensores PIR;
- Detecção de ruído utilizando sensores KY-038;
- Simulação de duas cabines com monitoramento de ocupação;
- LEDs indicadores para sinalização visual do estado das cabines;
- Monitoramento de temperatura, umidade e ruído;
- Geração de alertas quando a umidade e temperatura ultrapassa os níveis recomendados para a conservação dos livros.
- Geração de alertas quando a biblioteca está muito barulhenta.
- Geração de relatórios do ambiente.

## Circuito

<p align="center">
  <img src="https://github.com/kaillanecmartins/monitoramento_de_bibliotecas/blob/main/img/circuito.png?raw=true"
       alt="Circuito original do projeto"
       width="400">
</p>

<p align="center">
  <img src="https://github.com/Laer-tty/monitoramento_de_bibliotecas/blob/main/img/circuito_novo.png?raw=true"
       alt="Circuito do projeto"
       width="400">
</p>

Acesse o circuito no Wokwi para visualizar a simulação do projeto.
- Circuito original -> https://wokwi.com/projects/463128722414280705
- Circuito utilizado -> https://wokwi.com/projects/479078409332914177

## Instruções de Execução

### Pré Requisitos:

- Arduino IDE instalado;
- Placa ESP32 instalada;
- Bibliotecas WiFi, PubSubClient, DHT e ArduinoJson instaladas;

### Execução:

1. No Arduino IDE abra o código main.ino na pasta main do projeto
2. Incluia suas credenciais de wifi no código
3. Carregue o código na placa ESP32 já com as conexões indicadas no circuito
4. Abra o dashboard do projeto através do link na aba `Dashboard`

## Instruções de uso no simulador

1. Acesse o link do circuito na aba `Circuito`
2. Execute o projeto
3. Acesse o link do dashboard na aba `Dashboard`

## Dashboard

### Tela inicial

![Tela Inicial](https://github.com/kaillanecmartins/monitoramento_de_bibliotecas/blob/main/img/tela_inicial.png)

### Dashboard do Estudante

![Dashboard do estudante](https://github.com/kaillanecmartins/monitoramento_de_bibliotecas/blob/main/img/dashboard_estudante.png)
![Mapa de cabines](https://github.com/kaillanecmartins/monitoramento_de_bibliotecas/blob/main/img/mapa_cabines.png)

### Dashboard do Bibliotecário

Antigo:
![Dashboard do bibliotecário](https://github.com/kaillanecmartins/monitoramento_de_bibliotecas/blob/main/img/dashboard_bibliotecario.png)
Novo:
![Dashboard do bibliotecário](https://github.com/Laer-tty/monitoramento_de_bibliotecas/blob/a867388ee46c4ae21ec8876f5b07b2d2c969ad57/img/dashboard_bibliotecario_novo.png)

### Relatório

![Relatório](https://github.com/Laer-tty/monitoramento_de_bibliotecas/blob/a867388ee46c4ae21ec8876f5b07b2d2c969ad57/img/relatorio.png)

## Vídeo de Funcionamento do Sistema

[Video](https://drive.google.com/file/d/1b2b0gx2zbRoHCRfOADh_H-kEmaKGwxtI/view?usp=sharing)

## Melhorias Futuras

Todas as melhorias futuras indicadas eu fiz, sendo elas:

- Implementar alertas visuais ou notificações para usuários que estiverem gerando excesso de ruído.
- Adicionar um sensor de detecção de ruído para monitoramento do nível sonoro da biblioteca.
- Implementar histórico e geração de relatórios sobre ocupação e condições ambientais.

Para novas melhorias:

- Adicionar um sensor de detecção de fogo para monitorar possível incêndio dentro da biblioteca.
- Adicionar um sensor de gás para detectar a qualidade do ar e ventilação.
- Melhorar a página de relatório (adicionar filtros, gráficos e adicionar um método de salvar os registros).
- Atualizar as cabines (mostrar quanto tempo está ocupada, adicionar métodos para bloquear ou reservar cabine).

## Problemas Encontrados

Durante o desenvolvimento tive apenas um problema, o sensor de presença PIR estava detectando a presença de muito longe e o ambiente frio dificultava o teste, caso aconteça isso uma boa opção é trocar por sensores ultrassônicos.
