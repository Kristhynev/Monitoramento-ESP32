# Monitoramento ESP32 + DHT22 + Firebase

Projeto IoT para monitoramento de temperatura e umidade usando ESP32, DHT22, Wi-Fi e Firebase Realtime Database.

## Componentes

- ESP32
- DHT22
- Wokwi para simulação
- Firebase Realtime Database
- HTML, CSS e JavaScript para o dashboard

## Ligação

| DHT22 | ESP32 |
|---|---|
| VCC | 3V3 |
| DATA | GPIO 15 |
| GND | GND |

## Funcionamento

O ESP32:

1. conecta ao Wi-Fi `Wokwi-GUEST`;
2. lê temperatura e umidade do DHT22;
3. atualiza `/sensor` no Firebase com a leitura atual;
4. cria uma nova entrada em `/historico` para cada leitura;
5. gera alerta quando a temperatura ultrapassa 30 °C.

## Estrutura do Firebase

```text
sensor/
  temperatura
  umidade
  limiteTemperatura
  alerta
  tempo

historico/
  <chave-gerada-pelo-firebase>/
    temperatura
    umidade
    limiteTemperatura
    alerta
    tempo
```

## Dashboard

Abra `dashboard_esp32.html` em um navegador.

O dashboard apresenta:

- temperatura atual;
- umidade atual;
- limite de temperatura;
- status normal/alerta;
- gráfico de temperatura;
- gráfico de umidade;
- histórico das últimas leituras;
- status da conexão com o Firebase.

## Configuração

O projeto usa:

```text
Firebase:
https://monitoramento-esp32-3df62-default-rtdb.firebaseio.com

Wi-Fi no Wokwi:
SSID: Wokwi-GUEST
Senha: vazia

DHT22:
GPIO 15

Limite:
30 °C
```

> Para um projeto real, configure regras de segurança do Firebase e não mantenha o banco aberto em modo de teste.

## Wokwi

O código do ESP32 está em `sketch.ino` e as dependências em `libraries.txt`.

O arquivo `diagram.json` deve ser exportado do projeto Wokwi original para este repositório caso você queira reproduzir o circuito automaticamente.
