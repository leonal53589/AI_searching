// DOM elements
const searchForm = document.getElementById('searchForm');
const searchInput = document.getElementById('searchInput');
const searchBtn = document.getElementById('searchBtn');
const resultsContainer = document.getElementById('resultsContainer');
const loading = document.getElementById('loading');

// Example query buttons
const exampleButtons = document.querySelectorAll('.example-btn');

// Event listener for form submission
searchForm.addEventListener('submit', async (e) => {
    e.preventDefault();
    const query = searchInput.value.trim();

    if (query) {
        await performSearch(query);
    }
});

// Event listeners for example queries
exampleButtons.forEach(button => {
    button.addEventListener('click', () => {
        const query = button.getAttribute('data-query');
        searchInput.value = query;
        performSearch(query);
    });
});

// Perform search function
async function performSearch(query) {
    // Show loading state
    loading.classList.add('active');
    searchBtn.disabled = true;

    try {
        // Make POST request to backend API
        const response = await fetch('/api/search', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/x-www-form-urlencoded',
            },
            body: `query=${encodeURIComponent(query)}`
        });

        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }

        const data = await response.json();

        // Hide loading state
        loading.classList.remove('active');
        searchBtn.disabled = false;

        // Display results
        displayResults(query, data);

    } catch (error) {
        console.error('Search error:', error);

        // Hide loading state
        loading.classList.remove('active');
        searchBtn.disabled = false;

        // Display error
        displayError(error.message);
    }
}

// Display search results
function displayResults(query, data) {
    // Clear previous results
    resultsContainer.innerHTML = '';

    // Create query display
    const queryDiv = document.createElement('div');
    queryDiv.className = 'query-display';
    queryDiv.innerHTML = `
        <h3>Your Query</h3>
        <p>${escapeHtml(query)}</p>
    `;
    resultsContainer.appendChild(queryDiv);

    // Create answer display
    const answerDiv = document.createElement('div');
    answerDiv.className = 'answer-display';

    if (data.error) {
        answerDiv.innerHTML = `
            <div class="error-message">
                <h3>Error</h3>
                <p>${escapeHtml(data.error)}</p>
            </div>
        `;
    } else {
        // Extract the AI response
        let answerText = '';

        if (data.choices && data.choices.length > 0) {
            // OpenAI-style response
            answerText = data.choices[0].message.content;
        } else if (data.response) {
            // Generic response format
            answerText = data.response;
        } else {
            // Fallback
            answerText = JSON.stringify(data, null, 2);
        }

        answerDiv.innerHTML = `
            <h3>Answer</h3>
            <div class="content">${escapeHtml(answerText)}</div>
        `;
    }

    resultsContainer.appendChild(answerDiv);

    // Smooth scroll to results
    resultsContainer.scrollIntoView({ behavior: 'smooth', block: 'nearest' });
}

// Display error message
function displayError(errorMessage) {
    resultsContainer.innerHTML = `
        <div class="error-message">
            <h3>Error</h3>
            <p>Failed to perform search: ${escapeHtml(errorMessage)}</p>
            <p>Please check your connection and try again.</p>
        </div>
    `;
}

// Escape HTML to prevent XSS
function escapeHtml(text) {
    const div = document.createElement('div');
    div.textContent = text;
    return div.innerHTML;
}

// Focus on search input on load
window.addEventListener('load', () => {
    searchInput.focus();
});

// Add enter key support for example buttons
exampleButtons.forEach(button => {
    button.addEventListener('keypress', (e) => {
        if (e.key === 'Enter') {
            button.click();
        }
    });
});
