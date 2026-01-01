# Mini Search Engine in C++

A file-based inverted index search engine prototype supporting keyword search (AND semantics), term-frequency ranking, and pagination via a CLI.

## Project Structure

```
search-engine/
 ├── data/              # Put .txt documents here to be indexed
 ├── src/
 │   ├── DocumentLoader.cpp  # Reads files from disk
 │   ├── InvertedIndex.cpp   # Manages word -> doc mapping
 │   ├── SearchEngine.cpp    # Orchestrates search & ranking
 │   ├── CLI.cpp             # User interaction
 │   └── main.cpp            # Entry point
 └── README.md
```

**Key Concept**: Each `.txt` file in `data/` is treated as one document. The filename is the Document ID.

## Features

1.  **File Ingestion**: Reads real text files from disk.
2.  **Inverted Index**: Efficient `unordered_map` based index for O(1) average lookup.
3.  **Ranking**: Simple term-frequency based scoring (sum of occurrences of all query terms in the doc).
4.  **Pagination**: Results are paginated (10 per page) to handle large result sets cleanly.
5.  **Clean CLI**: Professional command-line interface.

## How It Works

### Inverted Index
An inverted index maps words to the documents they appear in.
Structure: `Word -> { DocumentID -> Frequency }`
Example: "data" -> { "doc1.txt": 2, "notes.txt": 5 }

### Ranking Logic
For a query "data structures":
1.  Find docs containing "data".
2.  Find docs containing "structures".
3.  **AND Logic**: Keep only docs containing BOTH.
4.  **Scoring**: Score = (freq of "data") + (freq of "structures").
5.  **Sorting**: Descending order of score.

### Time & Space Complexity
-   **Indexing**: O(N * L) where N is number of words, L is avg word length.
-   **Search**: O(M * K) where M is query length, K is number of docs (worst case intersection). With hash maps, lookup is O(1).
-   **Space**: O(N * K) to store the inverted index.

## Usage

### Compilation
```sh
g++ -std=c++17 src/*.cpp -o search_engine
```

### Commands

**Index Data**
```
> INDEX data/
Indexed 4 documents successfully.
```

**Search**
```
> SEARCH search query
Found 5 results.
Doc: doc1.txt | Score: 10
...
Page 1/1
```

**Pagination**
```
> PAGE 2
Showing results 11-20
```

**Exit**
```
> EXIT
```

## Future Improvements
-   Stop word removal (e.g., "the", "is").
-   Stemming (e.g., "running" -> "run").
-   Persistent index (save/load index to disk).
