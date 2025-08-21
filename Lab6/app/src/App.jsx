import { useState } from 'react'
import './App.css'
import Page from './Page'

function App() {
  const [formData, setFormData] = useState({'k': '0', 'query': '', 'count': 5});
  const [results, setResults] =  useState([]);
  
  const handleSubmit = (e) => {
    e.preventDefault();

    setResults([]);
    const url = 'http://localhost:8080/query/ '+ encodeURIComponent(formData.query) + '/' + formData.count + '/' + (Number(formData.k) > 0 ? '1' : '0') + '/' + formData.k;

    fetch(url).then(res => res.json()).then(data => {
      let i = 0;
      data.forEach(el => {
        setResults(prev => [...prev, <Page key={i} fit={el.fit} title={el.title} link={el.url} />]);
        i += 1;
      });
      if (data == []) {
        setResults(<Page fit={0} title="No matchng results!" link="" />)
      }
    }).catch(err => console.error(err));
  }

  return (
    <div className="container">
    <main>
      <h1>SEARCH ENGINE</h1>
      <form onSubmit={handleSubmit}>
        <div className="row">
        <input type="text" className="query-input" onChange={e => setFormData(prev => ({...prev, 'query': e.target.value}))} value={formData.query} placeholder='Search query...'/>
        <button>
          <svg className="icon" xmlns="http://www.w3.org/2000/svg" x="0px" y="0px" viewBox="0 0 50 50" style={{fill: '#FFFFFF'}}>
            <path d="M 21 3 C 11.601563 3 4 10.601563 4 20 C 4 29.398438 11.601563 37 21 37 C 24.355469 37 27.460938 36.015625 30.09375 34.34375 L 42.375 46.625 L 46.625 42.375 L 34.5 30.28125 C 36.679688 27.421875 38 23.878906 38 20 C 38 10.601563 30.398438 3 21 3 Z M 21 7 C 28.199219 7 34 12.800781 34 20 C 34 27.199219 28.199219 33 21 33 C 13.800781 33 8 27.199219 8 20 C 8 12.800781 13.800781 7 21 7 Z"></path>
          </svg>
        </button>
        </div>
        <div className="row flex-row">
        <div>
        <label>
          Number of results:
          <input type="number" className="res-input" onChange={e => setFormData(prev => ({...prev, 'count': e.target.value}))} value={formData.count}></input>
        </label>
        </div>
        <div>
        <label>
          Low rank approximation:
          <select value={formData.k} onChange={e => setFormData(prev => ({...prev, 'k': e.target.value}))}>
            <option value="0">None</option>
            <option value="100">100</option>
            <option value="1000">1000</option>
            <option value="5000">5000</option>
            <option value="10000">10000</option>
          </select>
        </label>
        </div>
        </div>
      </form>
    </main>
    <div>
        {results}
      </div>
    </div>
  )
}

export default App
