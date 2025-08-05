#ifndef WEBUI_HTML_H
#define WEBUI_HTML_H

const char webui_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title></title>
    <style>
      body {
        margin: 0;
        height: 100vh;
        background-color: #111;
        display: flex;
        justify-content: center;
        align-items: center;
        font-family: sans-serif;
        color: white;
      }

      .power-container {
        display: flex;
        flex-direction: column;
        align-items: center;
        gap: 1rem;
        max-width: 90vw;
      }

      #pwrbtn {
        font-size: 10vw;
        background: none;
        border: none;
        cursor: pointer;
        color: #888888;
        transition: color 0.4s ease, transform 0.2s ease;
      }
      #pwrbtn:disabled {
        cursor: wait;
        transform: scale(0.95);
      }
      #pwrbtn.on {
        color: #00ff00;
      }
      #pwrbtn.off {
        color: #ff0000;
      }
      #pwrbtn.turning-on {
        color: #008000;
      }
      #pwrbtn.turning-off {
        color: #800000;
      }

      #status-label {
        font-size: 5vw;
        text-align: center;
      }

      @media (max-width: 600px) {
        #pwrbtn {
          font-size: 20vw;
        }
        #status-label {
          font-size: 8vw;
        }
      }
    </style>
</head>
<body>
    <div class="power-container">
        <button id="pwrbtn" onclick="press_pwrbtn()" disabled>⏻</button>
        <div id="status-label">LOADING</div>
    </div>

    <script>
      //[ solver ctrl+r issue
      document.getElementById('pwrbtn').disabled = true;
      //]

      async function ping_server() {
        try {
          const response = await fetch("http://192.168.1.90/ping_server");
          const result = await response.json();
          return result;
        } catch (error) {
          console.error('Ping failed:', error);
          return { reachable: false, error: error.message };
        }
      }

      async function press_pwrbtn() {
        document.getElementById('pwrbtn').disabled = true; // just in case immediately disable
        document.getElementById('status-label').textContent = "LOADING";

        try {
          const response = await fetch("http://192.168.1.90/press_pwrbtn");
          const result = await response.json();

          let pwrbtn = document.getElementById('pwrbtn');
          switch (pwrbtn.className) {
            case "on":
              pwrbtn.className = "turning-off";
              break;
            case "off":
              pwrbtn.className = "turning-on";
              break;
          }
          await new Promise(r => setTimeout(r, 2000)); // TODO: fix by implementing PWRLED in wol.ino
          update_gui();

          return result;
        } catch (error) {
          console.error('Press failed:', error);
          return { status: "failed" , error: error.message };
        }
      }

      async function update_gui() {
        const status = document.getElementById('status-label');
        const pwrbtn = document.getElementById('pwrbtn');
        pwrbtn.disabled = true;

        let res;
        try {
          res = await ping_server();
        } catch (error) {
          console.error(error.message);
          status.textContent = "ESP32 server is down!";
          return;
        }
        console.log("[UPDATE]:", res);

        if (res.processing_press) {
          setTimeout(update_gui, 1500);
        } else {
          if (res.reachable) {
            pwrbtn.className = "on";
            status.textContent = "ON";
          } else {
            pwrbtn.className = "off";
            status.textContent = "OFF";
          }

          pwrbtn.disabled = false;
        }
      }

      document.addEventListener('DOMContentLoaded', () => {
        update_gui();
      });
    </script>
</body>
</html>

)rawliteral";

#endif
