# Vinheria Agnello - CP02 Edge Computing

Projeto desenvolvido para o Checkpoint 02 da disciplina de Edge Computing & Computer Systems da FIAP.

O sistema realiza o monitoramento inteligente do ambiente da Vinheria Agnello, controlando luminosidade, temperatura e umidade para garantir a qualidade do armazenamento dos vinhos.

---

# Integrantes

- Bruno Gonçalves Minitti - RM: 571981
- Felipe Ilek Felice - RM: 571322
- Lucas Ferreira Rodrigues Silva - RM: 569742
- Nicolas Gomes de Almeida - RM: 573079
- Michel Tatsuya Hanada - RM: 571987
- Marcos Vinícius Serafim Tudisco Mendes - RM: 569366

---

# Objetivo do Projeto

Desenvolver um sistema embarcado utilizando Arduino capaz de:

- Monitorar luminosidade
- Monitorar temperatura
- Monitorar umidade
- Exibir informações em LCD I2C
- Gerar alertas visuais e sonoros
- Utilizar RTC para horário em tempo real
- Utilizar EEPROM para salvar configurações
- Implementar sistema de botões push button
- Implementar média de valores em 10 segundos
- Implementar calibração automática do sensor LDR

---

# Componentes Utilizados

## Hardware

- Arduino Uno
- LCD 16x2 I2C
- Sensor DHT22
- Sensor LDR
- RTC DS1307
- 3 LEDs
- Buzzer
- 3 Push Buttons
- Protoboard
- Resistores

---

# Funcionalidades

## Temperatura
Monitoramento contínuo da temperatura do ambiente.

---

## Umidade
Leitura da umidade do ambiente utilizando o DHT22.

---

## Luminosidade
Leitura da luminosidade através do LDR utilizando map() para converter os valores em porcentagem.

---

## Sistema de Alertas

### LED Verde
Ambiente em condições ideais.

### LED Amarelo
Nível de alerta.

### LED Vermelho
Nível crítico.

### Buzzer
Ativado em situações de alerta e crítico.

---

# Display LCD

O display apresenta:

- Temperatura
- Umidade
- Luminosidade
- Horário
- Idioma selecionado
- Unidade de temperatura

Também apresenta animação inicial com mensagem de boas-vindas.

---

# Push Buttons

Os botões possuem as seguintes funções:

| Botão | Função |
|---|---|
| BTN1 | Troca de telas |
| BTN2 | Troca unidade °C/°F |
| BTN3 | Troca idioma PT/EN |

---

# RTC

O RTC DS1307 é utilizado para manter o horário em tempo real.

---

# EEPROM

A EEPROM é utilizada para salvar:

- Idioma
- Unidade de temperatura

Mesmo após desligar o sistema.

---

# Média dos Sensores

O sistema realiza média das leituras durante intervalos de 10 segundos para melhorar estabilidade e precisão.

---

# Calibração Automática

O sensor LDR possui calibração automática dinâmica para adaptação ao ambiente.

---

# Simulação Wokwi

(https://wokwi.com/projects/464653128920643585)

---

# Imagens do Projeto

## Circuito

![Circuito](imagens/image.png)

---



# ▶Como Executar

1. Abrir o projeto no Wokwi
2. Iniciar simulação
3. Aguardar alguns segundos para a compilação total
4. Utilizar os botões para navegar entre telas
5. Alterar luminosidade para testar alertas
6. Verificar LEDs e buzzer

---

# Bibliotecas Utilizadas

```cpp
Wire.h
LiquidCrystal_I2C.h
DHT.h
RTClib.h
EEPROM.h
```

---

# Vídeo Explicativo

Adicionar link do vídeo aqui.

---

# FIAP

Projeto acadêmico desenvolvido para a disciplina:

Edge Computing & Computer Systems
FIAP - Faculdade de Informática e Administração Paulista