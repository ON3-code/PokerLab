
    const express = require('express');
    const cors = require('cors');
    const { spawn } = require('child_process');
    const path = require('path');

    const app = express();

    app.use(cors());
    app.use(express.json());

    app.post('/api/equity', (req, res) => {
        const { hands, community, mode } = req.body;

        if (!Array.isArray(hands) || hands.length < 2 ||
            hands.length > 10 || !Array.isArray(community) ||
            community.length > 5 ||
            !hands.every(hand => Array.isArray(hand) && hand.length === 2) ||
            !['quick', 'exact'].includes(mode)) {
            return res.status(400).json({ error: 'Invalid input' });
        }

        const cards = [...hands.flat(), ...community];

        if (new Set(cards).size !== cards.length) {
            return res.status(400).json({ error: 'Duplicate cards detected' });
        }

        const input = [
            hands.length,
            ...hands.map(hand => hand.join(' ')),
            community.length,
            community.join(' '),
            mode
        ].join('\n') + '\n';

        const exePath = path.resolve(
        __dirname,
        process.platform === 'win32' ? '../poker.exe' : '../poker'
    );

        const Childprocess = spawn(exePath);

        let output = '';
        let error = '';

        Childprocess.stdout.on('data', data => {
            output += data.toString();
        });

        Childprocess.stderr.on('data', data => {
            error += data.toString();
        });

        Childprocess.on('error', err => {
            res.status(500).json({ error: err.message });
        });

        Childprocess.on('close', code => {
            if (code !== 0) {
                return res.status(500).json({
                    error: error || 'C++ calculation failed'
                });
            }

            try {
                res.json(JSON.parse(output));
            } catch {
                res.status(500).json({ error: 'Invalid C++ response' });
            }
        });

        Childprocess.stdin.write(input);
        Childprocess.stdin.end();
    });

    const PORT = process.env.PORT || 3000;

    app.listen(PORT, () => {
        console.log(`PokerLab backend running on port ${PORT}`);
    });