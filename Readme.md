# GitLite

**Simplified Git-like version control system using tree structures and Merkle hashing in C++.**

## Overview

GitLite allows users to initialize repositories with large CSV datasets, choose a tree structure (AVL, B-tree, or Red-Black tree) for indexing, and persist the tree as filesystem-backed nodes. It supports commits, branching, checkout, history logging, and integrity verification via Merkle-style hashing.

## Key Features

- Repository initialization with tree selection (AVL / B / Red-Black)
- Commit with messages
- Branch creation and checkout (folder-based)
- Log/history view per branch
- Data integrity detection using combined hashes (Merkle approach)
- Efficient change transfer by comparing hashes
- Persistent node storage (each tree node as a separate file)