<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
    <title>Will You Be My Valentine?</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
            -webkit-tap-highlight-color: transparent;
        }
        body {
            font-family: system-ui, -apple-system, sans-serif;
            background: linear-gradient(135deg, #ff9a9e 0%, #fecfef 50%, #fecfef 100%);
            height: 100vh;
            overflow: hidden;
            position: relative;
            display: flex;
            flex-direction: column;
            justify-content: center;
            align-items: center;
            color: #fff;
            touch-action: manipulation;
        }
        #question {
            font-size: clamp(1.8em, 8vw, 3em);
            text-align: center;
            margin-bottom: clamp(1em, 5vh, 2em);
            text-shadow: 2px 2px 8px rgba(0,0,0,0.4);
            z-index: 10;
            padding: 0 1em;
        }
        .buttons {
            display: flex;
            flex-direction: column;
            gap: 1.5em;
            z-index: 10;
            width: 90%;
            max-width: 400px;
        }
        button {
            padding: clamp(1em, 4vw, 1.5em) clamp(2em, 8vw, 3em);
            font-size: clamp(1.2em, 6vw, 1.8em);
            border: none;
            border-radius: 50px;
            cursor: pointer;
            transition: all 0.3s ease;
            box-shadow: 0 10px 20px rgba(0,0,0,0.3);
            min-height: 70px;
            -webkit-appearance: none;
            appearance: none;
        }
        #yesBtn {
            background: linear-gradient(135deg, #ff6b9d, #ff1493);
            color: white;
        }
        #yesBtn:active {
            transform: scale(0.95);
            box-shadow: 0 8px 16px rgba(0,0,0,0.4);
        }
        #noBtn {
            background: linear-gradient(135deg, #ff8e8e, #ff6b6b);
            color: white;
            position: absolute;
            transition: all 0.4s cubic-bezier(0.68, -0.55, 0.265, 1.55);
            width: clamp(150px, 40vw, 250px);
        }
        #noBtn:active {
            transform: scale(0.95);
        }
        #successMsg {
            display: none;
            position: fixed;
            top: 50%;
            left: 50%;
            transform: translate(-50%, -50%);
            text-align: center;
            font-size: clamp(1.4em, 6vw, 2em);
            background: rgba(255,255,255,0.95);
            color: #ff1493;
            padding: clamp(2em, 8vh, 3em);
            border-radius: 25px;
            box-shadow: 0 20px 50px rgba(0,0,0,0.4);
            z-index: 20;
            max-width: 90%;
        }
        .balloon {
            position: absolute;
            width: clamp(40px, 8vw, 70px);
            height: clamp(55px, 12vw, 90px);
            background: radial-gradient(circle at 30% 30%, #ff69b4, #ff1493);
            border-radius: 50% 50% 50% 50% / 60% 60% 40% 40%;
            animation: float 7s ease-in-out infinite;
            box-shadow: 0 6px 16px rgba(0,0,0,0.3);
        }
        .balloon::after {
            content: '';
            position: absolute;
            bottom: -20px;
            left: 50%;
            transform: translateX(-50%);
            width: 3px;
            height: 25px;
            background: linear-gradient(to bottom, #333, transparent);
        }
        @keyframes float {
            0%, 100% { transform: translateY(0) rotate(-3deg) translateX(0); }
            33% { transform: translateY(-15px) rotate(1deg) translateX(10px); }
            66% { transform: translateY(-30px) rotate(-1deg) translateX(-10px); }
        }
        .hearts {
            position: fixed;
            top: 0;
            left: 0;
            width: 100%;
            height: 100%;
            pointer-events: none;
            z-index: 15;
        }
        .heart {
            position: absolute;
            font-size: clamp(20px, 5vw, 35px);
            color: #ff69b4;
            animation: heartFloat 4s ease-out forwards;
        }
        @keyframes heartFloat {
            0% { opacity: 1; transform: translateY(100vh) rotate(0deg) scale(0); }
            50% { opacity: 1; transform: translateY(50vh) rotate(180deg) scale(1); }
            100% { opacity: 0; transform: translateY(0) rotate(360deg) scale(0); }
        }
        @media (max-width: 480px) {
            .buttons { gap: 1em; }
            button { min-height: 80px; }
        }
    </style>
</head>
<body>
    <h1 id="question">Will you be my Valentine? 💕</h1>
    <div class="buttons" id="buttonsContainer">
        <button id="yesBtn">Yes ❤️</button>
        <button id="noBtn">No 😢</button>
    </div>
    <div id="successMsg">
        I knew you would say yes! 😍<br>
        i lovee uh soo much muahh💋 
        thank you for being in my lifee shoneee meri jann mera bchaa 🫶🏻🫀😘  💖
    </div>
    <div class="hearts" id="hearts"></div>

    <script>
        // Mobile-optimized: Prevent zoom, larger touch areas
        document.addEventListener('touchstart', function(event) {
            if (event.touches.length > 1) event.preventDefault();
        }, {passive: false});
        let lastTouchEnd = 0;
        document.addEventListener('touchend', function(event) {
            const now = (new Date()).getTime();
            if (now - lastTouchEnd <= 300) event.preventDefault();
            lastTouchEnd = now;
        }, false);

        // Create more balloons for mobile screens
        const balloonCount = window.innerWidth < 768 ? 12 : 8;
        for (let i = 0; i < balloonCount; i++) {
            const balloon = document.createElement('div');
            balloon.className = 'balloon';
            balloon.style.left = Math.random() * 100 + '%';
            balloon.style.animationDelay = (Math.random() * 7) + 's';
            balloon.style.animationDuration = (Math.random() * 3 + 5) + 's';
            document.body.appendChild(balloon);
        }

        // No button dodges on hover/touch (touch uses mouseenter for compatibility)
        const noBtn = document.getElementById('noBtn');
        const dodge = () => {
            const maxX = window.innerWidth - noBtn.offsetWidth - 20;
            const maxY = window.innerHeight - noBtn.offsetHeight - 20;
            noBtn.style.left = Math.random() * maxX + 'px';
            noBtn.style.top = Math.random() * maxY + 'px';
        };
        noBtn.addEventListener('mouseenter', dodge);
        noBtn.addEventListener('touchstart', dodge, {passive: false});

        // Yes button success
        document.getElementById('yesBtn').addEventListener('click', handleYes);
        document.getElementById('yesBtn').addEventListener('touchend', handleYes);

        function handleYes(e) {
            e.preventDefault();
            document.getElementById('question').style.display = 'none';
            document.getElementById('buttonsContainer').style.display = 'none';
            document.getElementById('successMsg').style.display = 'block';
            createHearts();
        }

        // Enhanced hearts
        function createHearts() {
            const heartsContainer = document.getElementById('hearts');
            const heartCount = window.innerWidth < 768 ? 30 : 20;
            for (let i = 0; i < heartCount; i++) {
                setTimeout(() => {
                    const heart = document.createElement('div');
                    heart.className = 'heart';
                    heart.innerHTML = ['💖', '💕', '❤️', '💗'][Math.floor(Math.random() * 4)];
                    heart.style.left = Math.random() * 100 + '%';
                    heart.style.animationDelay = (Math.random() * 2) + 's';
                    heart.style.animationDuration = (Math.random() * 2 + 3) + 's';
                    heartsContainer.appendChild(heart);
                    setTimeout(() => heart.remove(), 5000);
                }, i * 80);
            }
        }
    </script>
</body>
</html>