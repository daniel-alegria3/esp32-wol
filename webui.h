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
      .power-icon {
        width: 1em;
        height: 1em;
        fill: currentColor;
        display: inline-block;
        vertical-align: middle;
        transform: scale(1);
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
        transform: scale(0.85);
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
    <script>
      async function query_server() {
        try {
          const response = await fetch("http://192.168.1.90/query_server");
          const result = await response.json();
          return result;
        } catch (error) {
          console.error('Query failed:', error);
          return { status: "failed", error: error.message };
        }
      }

      async function press_pwrbtn() {
        try {
          const response = await fetch("http://192.168.1.90/press_pwrbtn");
          const result = await response.json();
          return result;
        } catch (error) {
          console.error('Press failed:', error);
          return { status: "failed" , error: error.message };
        }
      }
    </script>
</head>
<body>
    <div class="power-container">
        <button id="pwrbtn" onclick="push_gui_pwrbtn()" disabled>
            <svg class="power-icon" viewBox="0 0 30.143 30.143">
                <path d="M20.034,2.357v3.824c3.482,1.798,5.869,5.427,5.869,9.619c0,5.98-4.848,10.83-10.828,10.83c-5.982,0-10.832-4.85-10.832-10.83c0-3.844,2.012-7.215,5.029-9.136V2.689C4.245,4.918,0.731,9.945,0.731,15.801c0,7.921,6.42,14.342,14.34,14.342c7.924,0,14.342-6.421,14.342-14.342C29.412,9.624,25.501,4.379,20.034,2.357z"/>
                <path d="M14.795,17.652c1.576,0,1.736-0.931,1.736-2.076V2.08c0-1.148-0.16-2.08-1.736-2.08c-1.57,0-1.732,0.932-1.732,2.08v13.496C13.062,16.722,13.225,17.652,14.795,17.652z"/>
            </svg>
        </button>
        <div id="status-label">loading...</div>
    </div>

    <script>
      //[ solver ctrl+r issue
      document.getElementById('pwrbtn').disabled = true;
      //]

      async function push_gui_pwrbtn() {
        document.getElementById('pwrbtn').disabled = true; // just in case immediately disable
        document.getElementById('status-label').textContent = "loading...";
        await press_pwrbtn();
        setTimeout(query_state, 2000);
      }

      async function query_state() {
        const pwrbtn = document.getElementById('pwrbtn');
        const status = document.getElementById('status-label');

        let res;
        try {
          res = await query_server();
        } catch (error) {
          console.error(error.message);
          status.textContent = "Error!";
          return;
        }
        console.log("[UPDATE]:", res);

        if (res.status.includes("turning")) {
          pwrbtn.className = res.status;
          setTimeout(query_state, 1500);
        } else {
          pwrbtn.className = res.status;
          status.textContent = res.status.toUpperCase();
          pwrbtn.disabled = false;
        }
      }

      document.addEventListener('DOMContentLoaded', () => {
        query_state();
      });
    </script>
</body>
</html>

)rawliteral";

#endif
