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
        // TODO: make 'ON' and 'OFF' into colorful icons
        body {
            text-align: center;
            font-family: Arial, sans-serif;
            margin: 50px;
        }

        #status {
            font-size: 2rem;
            margin: 20px;
        }

        button {
            padding: 10px 20px;
            font-size: 1rem;
            margin: 5px;
        }
    </style>

    <script>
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
        try {
          const response = await fetch("http://192.168.1.90/press_pwrbtn");
          const result = await response.json();
          await new Promise(r => setTimeout(r, 2000)); // TODO: fix by implementing PWRLED in wol.ino
          update_gui();
          return result;
        } catch (error) {
          console.error('Press failed:', error);
          return { status: "failed" , error: error.message };
        }
      }
    </script>
</head>
<body>
    <div>
        <button id="pwrbtn" onclick="press_pwrbtn()" disabled>X</button>
        <div id="status">Loading status...</div>
    </div>

    <script>
      //[ solver ctrl+r issue
      document.getElementById('pwrbtn').disabled = true;
      //]

      async function update_gui() {
        const status = document.getElementById('status');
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
            status.textContent = "ON";
          } else {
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
