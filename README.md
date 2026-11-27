# Campainha-acessivel
Projeto de campainha acessível para deficientes auditivos, feito com ESP32, que notifica o celular do usuário via API do Telegram.
## Integrantes do Grupo
- Felipe Carvalho de Moura
- Gustavo da Silva Silvestre
- Kauan Alves Pião
- Léo Caselato Vilaronga

## Como funciona
1. O ESP32 conecta ao Wi-Fi (o LED verde indica conexão estabelecida).
2. O visitante aperta o botão. Uma interrupção sinaliza o evento, com debounce de 200 ms.
3. O buzzer toca uma melodia curta, como retorno ao visitante.
4. O LED vermelho acende e o ESP32 envia a mensagem "🔔 Campainha acionada! Tem alguém na porta." ao Telegram via API de bots.
5. O resultado (sucesso ou falha) aparece no Monitor Serial.

## Tutorial: criando o bot do Telegram

Você precisa de duas informações: o token do bot e o ID do chat para onde as mensagens serão enviadas.

### 1. Criar o bot e obter o token
- No Telegram, procure por @BotFather (o bot oficial, com selo de verificado) e abra a conversa.
- Envie o comando /newbot.
- Escolha um nome para o bot (ex.: Campainha Acessível).
- Escolha um nome de usuário, que deve terminar em bot (ex.: minha_campainha_bot).
- O BotFather responde com o token, no formato 123456789:ABCdefGHIjklMNOpqrSTUvwxYZ. Copie e guarde.
  
### 2. Iniciar a conversa com o bot

O bot só pode enviar mensagens para quem falou com ele antes.
- Procure pelo nome de usuário do seu bot (ou abra t.me/seu_bot).
- Toque em Iniciar / Start e envie uma mensagem qualquer, como "oi".

### 3. Descobrir o ID do chat
- No navegador, acesse https://api.telegram.org/botSEU_TOKEN/getUpdates (trocando SEU_TOKEN pelo token real)
- Procure no JSON o trecho "chat":{"id": ...}

### 4. Colocar token e ID no código
No arquivo wifi-scan.ino, preencha as constantes:
```
const char* BOT_TOKEN = "123456789:ABCdefGHIjklMNOpqrSTUvwxYZ";
const char* CHAT_ID   = "987654321";
```

## Rodando o projeto

- Crie um projeto ESP32 na Wokwi e importe wifi-scan.ino e diagram.json.
- Preencha BOT_TOKEN e CHAT_ID.
- Use a rede virtual Wokwi-GUEST (sem senha) no Wi-Fi.
- Inicie a simulação, aguarde o LED verde acender e clique no botão.


