import { useState, useEffect, useRef } from 'react'
import './App.css'

const ranks = ['A', 'K', 'Q', 'J', '10', '9', '8', '7', '6', '5', '4', '3', '2']

const suits = [
  { value: 'S', symbol: '♠', name: 'Spades', color: 'black' },
  { value: 'H', symbol: '♥', name: 'Hearts', color: 'red' },
  { value: 'D', symbol: '♦', name: 'Diamonds', color: 'red' },
  { value: 'C', symbol: '♣', name: 'Clubs', color: 'black' }
]

const deck = ranks.flatMap(rank =>
  suits.map(suit => ({
    value: rank + suit.value,
    rank,
    symbol: suit.symbol,
    color: suit.color
  }))
)

function App() {
  const [numPlayers, setNumPlayers] = useState(2)

  const [playerHands, setPlayerHands] = useState([
    ['', ''],
    ['', '']
  ])

  const [communityCards, setCommunityCards] = useState(Array(5).fill(''))
  const [mode, setMode] = useState('quick')
  const [activeSlot, setActiveSlot] = useState(null)
const [error, setError] = useState('')
const [equityResults, setEquityResults] = useState([])
const [loading, setLoading] = useState(false)
const [apiError, setApiError] = useState('')
const requestId = useRef(0)
  function changePlayerCount(count) {
    setNumPlayers(count)

    setPlayerHands(previous =>
      Array.from({ length: count }, (_, index) =>
        previous[index] || ['', '']
      )
    )

    setActiveSlot(null)
  }

  function openPicker(slot) {
    setActiveSlot(slot)
  }

  
function selectCard(value) {
  if (!activeSlot) return

  setError('')

  if (activeSlot.type === 'player') {
    const updatedHands = playerHands.map((hand, index) =>
      index === activeSlot.playerIndex
        ? hand.map((card, cardIndex) =>
            cardIndex === activeSlot.cardIndex ? value : card
          )
        : hand
    )

    setPlayerHands(updatedHands)

    const nextIndex = [1, 0].find(index =>
      index !== activeSlot.cardIndex &&
      updatedHands[activeSlot.playerIndex][index] === ''
    )

    if (nextIndex !== undefined) {
      setActiveSlot({
        ...activeSlot,
        cardIndex: nextIndex
      })
    } else {
      setActiveSlot(null)
    }
  } else {
    const updatedCommunity = communityCards.map((card, index) =>
      index === activeSlot.cardIndex ? value : card
    )

    setCommunityCards(updatedCommunity)

    let nextIndex = -1

    for (let i = activeSlot.cardIndex + 1; i < 5; i++) {
      if (updatedCommunity[i] === '') {
        nextIndex = i
        break
      }
    }

    if (nextIndex === -1) {
      for (let i = 0; i < activeSlot.cardIndex; i++) {
        if (updatedCommunity[i] === '') {
          nextIndex = i
          break
        }
      }
    }

    if (nextIndex !== -1) {
      setActiveSlot({
        ...activeSlot,
        cardIndex: nextIndex
      })
    } else {
      setActiveSlot(null)
    }
  }
}


  function clearCard(slot, event) {
    event.stopPropagation()
        setError('')
    if (slot.type === 'player') {
      setPlayerHands(previous =>
        previous.map((hand, index) =>
          index === slot.playerIndex
            ? hand.map((card, cardIndex) =>
                cardIndex === slot.cardIndex ? '' : card
              )
            : hand
        )
      )
    } else {
      setCommunityCards(previous =>
        previous.map((card, index) =>
          index === slot.cardIndex ? '' : card
        )
      )
    }
  }
async function calculateEquity() {
  for (let i = 0; i < numPlayers; i++) {
    if (playerHands[i].some(card => card === '')) {
      setError(`Please select both cards for Player ${i + 1}.`)
      return
    }
  }

  setError('')
  setApiError('')
  setLoading(true)

  const currentRequest = ++requestId.current

  try {
    const response = await fetch('https://pokerequity.onrender.com/api/equity', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({
        hands: playerHands,
        community: communityCards.filter(card => card !== ''),
        mode
      })
    })

    const data = await response.json()

    if (!response.ok) {
      throw new Error(data.error || 'Calculation failed')
    }

    if (currentRequest === requestId.current) {
      setEquityResults(data.results)
    }
  } catch (err) {
    if (currentRequest === requestId.current) {
      setApiError(err.message)
    }
  } finally {
    if (currentRequest === requestId.current) {
      setLoading(false)
    }
  }
}
useEffect(() => {
  if (playerHands.some(hand => hand.some(card => card === ''))) {
    setEquityResults([])
    setApiError('')
    return
  }

  const currentRequest = ++requestId.current

  const timer = setTimeout(async () => {
    setLoading(true)
    setApiError('')

    try {
      const response = await fetch('https://pokerequity.onrender.com/api/equity', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({
          hands: playerHands,
          community: communityCards.filter(card => card !== ''),
          mode: 'quick'
        })
      })

      const data = await response.json()

      if (!response.ok) {
        throw new Error(data.error || 'Calculation failed')
      }

      if (currentRequest === requestId.current) {
        setEquityResults(data.results)
      }
    } catch (err) {
      if (currentRequest === requestId.current) {
        setApiError(err.message)
      }
    } finally {
      if (currentRequest === requestId.current) {
        setLoading(false)
      }
    }
  }, 300)

  return () => clearTimeout(timer)
}, [playerHands, communityCards, numPlayers])
  function renderCard(slot) {
    let value = ''

    if (slot.type === 'player') {
      value = playerHands[slot.playerIndex][slot.cardIndex]
    } else {
      value = communityCards[slot.cardIndex]
    }

    const selected = deck.find(card => card.value === value)

    return (
      <div className="card-slot" key={`${slot.type}-${slot.playerIndex ?? 'board'}-${slot.cardIndex}`}>
        <button
          className={`playing-card ${selected ? selected.color : 'empty-card'}`}
          onClick={() => openPicker(slot)}
          type="button"
        >
          {selected ? (
            <>
              <span className="card-rank">{selected.rank}</span>
              <span className="card-suit">{selected.symbol}</span>
              <span className="change-hint">CHANGE</span>
            </>
          ) : (
            <>
              <span className="card-placeholder">+</span>
              <span className="add-hint">ADD CARD</span>
            </>
          )}
        </button>

        {selected && (
          <button
            className="remove-card"
            onClick={(event) => clearCard(slot, event)}
            type="button"
          >
            ×
          </button>
        )}
      </div>
    )
  }

  const allSelectedCards = [
    ...playerHands.flat(),
    ...communityCards
  ].filter(card => card !== '')

  const selectedCount = allSelectedCards.length
  const knownCardCount = allSelectedCards.length
const remainingCards = 52 - knownCardCount
const canShowOuts = communityCards.filter(card => card !== '').length === 3 ||
                    communityCards.filter(card => card !== '').length === 4

  let currentValue = ''

  if (activeSlot) {
    currentValue = activeSlot.type === 'player'
      ? playerHands[activeSlot.playerIndex][activeSlot.cardIndex]
      : communityCards[activeSlot.cardIndex]
  }

  const selectedCard = deck.find(card => card.value === currentValue)
const chartColors = [
  '#38bdf8',
  '#f97316',
  '#a78bfa',
  '#34d399',
  '#facc15',
  '#fb7185',
  '#818cf8',
  '#2dd4bf',
  '#c084fc',
  '#94a3b8'
]

let cumulative = 0

const pieGradient = equityResults.length > 0
  ? equityResults.map((result, index) => {
      const start = cumulative
      cumulative += result.equity

      return `${chartColors[index]} ${start}% ${cumulative}%`
    }).join(', ')
  : ''
  return (
    <div className="app">
      <header className="navbar">
        <div className="brand">
          <span className="brand-icon">♠</span>
          <span>POKER<span className="brand-highlight">LAB</span></span>
        </div>
        <span className="header-tag">TEXAS HOLD'EM EQUITY CALCULATOR</span>
      </header>

      <main className="main-content">
        <section className="intro">
          <p className="eyebrow">KNOW YOUR ODDS</p>
          <h1>Calculate your <span>equity.</span></h1>
          <p className="subtitle">
            Select your cards, deal the board, and discover your winning chances.
          </p>
        </section>

        <section className="calculation-panel player-count-panel">
          <div>
            <h2>Number of Players</h2>
            <p>Choose how many players are at your table.</p>
          </div>

          <div className="player-count-buttons">
            {Array.from({ length: 9 }, (_, index) => index + 2).map(count => (
              <button
                key={count}
                className={numPlayers === count ? 'player-count-button active' : 'player-count-button'}
                onClick={() => changePlayerCount(count)}
              >
                {count}
              </button>
            ))}
          </div>
        </section>

        <section className="poker-table">
          <div className="table-label">YOUR TABLE · {numPlayers} PLAYERS</div>

          <div className="players">
            {playerHands.map((hand, playerIndex) => (
              <div className="player-section" key={playerIndex}>
                <div className="player-heading">
                  <span className={`player-dot ${playerIndex > 0 ? 'opponent' : ''}`}></span>
                  <h2>PLAYER {playerIndex + 1}</h2>
                  {playerIndex === 0 && <span className="you-tag">YOU</span>}
                </div>

                <div className="cards-row">
                  {renderCard({
                    type: 'player',
                    playerIndex,
                    cardIndex: 0
                  })}

                  {renderCard({
                    type: 'player',
                    playerIndex,
                    cardIndex: 1
                  })}
                </div>
              </div>
            ))}
          </div>

          <div className="community-section">
            <div className="community-heading">
              <h2>COMMUNITY CARDS</h2>
              <span>BOARD</span>
            </div>

            <div className="community-cards">
              {communityCards.map((card, index) =>
                renderCard({
                  type: 'community',
                  cardIndex: index
                })
              )}
            </div>
          </div>
        </section>

        <section className="calculation-panel">
          <div className="mode-section">
            <div>
              <h2>Calculation Mode</h2>
              <p>Choose how to calculate your equity.</p>
            </div>

            <div className="mode-buttons">
              <button
                className={mode === 'quick' ? 'mode-button active' : 'mode-button'}
                onClick={() => setMode('quick')}
              >
                Quick Estimate
              </button>

              <button
                className={mode === 'exact' ? 'mode-button active' : 'mode-button'}
                onClick={() => setMode('exact')}
              >
                Exact Calculation
              </button>
            </div>
          </div>

          <p className="selection-count">
            {selectedCount} of {numPlayers * 2 + 5} cards selected
          </p>

          {error && <p className="error-message">{error}</p>}

<button
  className="calculate-button"
  onClick={calculateEquity}
>
  Calculate Equity <span>→</span>
</button>
        </section>
              {equityResults.length > 0 && (
  <section className="calculation-panel results-panel">
    <h2>Equity Results</h2>
    <p className="results-subtitle">
      {loading ? 'Updating probabilities...' : 'Your current winning probabilities'}
    </p>

    <div className="results-content">
      <div
        className="equity-pie"
        style={{
          background: `conic-gradient(${pieGradient})`
        }}
      >
        <div className="pie-center">
          <strong>{numPlayers}</strong>
          <span>PLAYERS</span>
        </div>
      </div>

      <div className="equity-legend">
        {equityResults.map((result, index) => (
          <div className="equity-player" key={index}>
            <div className="equity-player-heading">
              <span
                className="equity-color"
                style={{ background: chartColors[index] }}
              ></span>
              <strong>Player {index + 1}</strong>
              <strong>{result.equity.toFixed(2)}%</strong>
            </div>

            <div className="equity-details">
              {canShowOuts && (
  <div className="outs-section">
    <div className="outs-header">
      <div>
        <span className="outs-eyebrow">NEXT CARD ANALYSIS</span>
        <h3>Winning Outs</h3>
      </div>

      <div className="outs-count">
        <strong>{result.outsCount ?? 0}</strong>
        <span>OUTS</span>
      </div>
    </div>

    <div className="outs-probability">
      <div>
        <span>Next card winning chance</span>
        <strong>
          {remainingCards > 0
            ? ((result.outsCount / remainingCards) * 100).toFixed(1)
            : '0.0'}%
        </strong>
      </div>

      <div className="outs-progress">
        <div
          className="outs-progress-fill"
          style={{
            width: `${remainingCards > 0
              ? (result.outsCount / remainingCards) * 100
              : 0}%`
          }}
        />
      </div>
    </div>

    <div className="outs-cards">
      {(result.outs || []).length > 0 ? (
        result.outs.map(cardValue => {
          const card = deck.find(c => c.value === cardValue)

          return card ? (
            <div
              className={`outs-playing-card ${card.color}`}
              key={cardValue}
            >
              <span>{card.rank}</span>
              <span>{card.symbol}</span>
            </div>
          ) : null
        })
      ) : (
        <p className="no-outs">No immediate winning outs found.</p>
      )}
    </div>
  </div>
)}
              <span>Win: {result.win.toFixed(2)}%</span>
              <span>Tie: {result.tie.toFixed(2)}%</span>
            </div>
          </div>
        ))}
      </div>
    </div>
  </section>
)}

{apiError && <p className="error-message">{apiError}</p>}
        <footer>
          <span>POKERLAB</span>
          <span>Built for poker enthusiasts.</span>
        </footer>
      </main>

      {activeSlot !== null && (
        <div className="picker-overlay" onClick={() => setActiveSlot(null)}>
          <div className="picker-modal" onClick={event => event.stopPropagation()}>
            <div className="picker-header">
              <div>
                <p className="eyebrow">CHOOSE YOUR CARD</p>
                <h2>Select a card</h2>
                <p className="picker-subtitle">
                  {activeSlot.type === 'player'
                    ? `Player ${activeSlot.playerIndex + 1} · Card ${activeSlot.cardIndex + 1}`
                    : `Community · Card ${activeSlot.cardIndex + 1}`}
                </p>
              </div>

              <button
                className="close-picker"
                onClick={() => setActiveSlot(null)}
                type="button"
              >
                ×
              </button>
            </div>

            {selectedCard && (
              <p className="currently-selected">
                Currently selected: {selectedCard.rank}{selectedCard.symbol}
              </p>
            )}

            {suits.map(suit => (
              <div className="suit-row" key={suit.value}>
                <div className={`suit-label ${suit.color}`}>
                  <span>{suit.symbol}</span>
                  <span>{suit.name}</span>
                </div>

                <div className="picker-cards">
                  {ranks.map(rank => {
                    const value = rank + suit.value
                    const unavailable =
                      allSelectedCards.includes(value) && currentValue !== value

                    return (
                      <button
                        key={value}
                        type="button"
                        disabled={unavailable}
                        className={`picker-card ${suit.color} ${
                          currentValue === value ? 'selected' : ''
                        }`}
                        onClick={() => selectCard(value)}
                      >
                        <span>{rank}</span>
                        <span>{suit.symbol}</span>
                      </button>
                    )
                  })}
                </div>
              </div>
            ))}

            <p className="picker-footer">
              {52 - selectedCount} cards available · Selected cards cannot be reused.
            </p>
          </div>
        </div>
      )}
    </div>
  )
}

export default App
