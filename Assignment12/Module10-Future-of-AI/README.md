# Assignment 12 – Module 10: Future of My Application

## Where the application is now

My record manager (see [Assignment 11, Module 13](../../Assignment11/Module13-Careers-Mini-Project/README.md)) stores records in `records.csv` and has Admin and Regular User roles. It validates every input before it changes data. Users can search by ID with binary search, by part of a name, or through a search assistant that understands requests like `find Morgan`. Right now the assistant is an offline mock that uses keyword matching.

## Five years from now

I imagine the record manager as a service a small office uses every day, with thousands of records, real logins, and an assistant backed by an AI model. C++ would still run the core: storage, search, and permission checks. AI would sit around that core to make it easier to use and faster to build.

## Three tasks AI could help automate

**1. Understanding search requests.**
The mock assistant only removes filler words and matches what's left. A real model could handle requests like "the Lee who was added last week" or a misspelled name. It would only turn the request into search terms. `RecordManager` would still do the lookup, so every result is a real record the user is allowed to see.
*Why:* Reading loose, everyday wording is what language models are good at. And because the model never touches the data directly, a wrong guess just gives a bad search, not a changed record.

**2. Generating tests for input validation.**
Every time I change the code, an AI tool could generate bad inputs and run them against the program: `12abc`, `1.5`, huge numbers, blank names, commas, 81-character names, duplicate IDs. In Module 8 I wrote those cases by hand.
*Why:* Testing (step 5 of the workflow) is repetitive, and AI is good at finding edge cases I didn't think of. The tests either pass or fail, so it's easy to check whether the AI's work is useful.

**3. Flagging messy data for review.**
When records are loaded or imported, AI could flag likely duplicates (`Sam Lee` and `Samuel Lee`), formatting problems, and lines that don't parse. Right now my program just skips a bad line and prints a count.
*Why:* With thousands of records, nobody can read every line. AI can sort out what needs attention. It would only *suggest* fixes; an admin would approve them.

## Two tasks human developers should stay responsible for

**1. Security and permissions.**
Deciding who can add, edit, or delete records, how passwords are stored, and what data can be sent to an AI service has to stay with a person. In my design the assistant is read-only and never decides permissions, and I'd keep it that way.
*Why:* A permission mistake can expose or destroy real people's data. Someone has to be accountable for that decision, and an AI tool can't be. This is step 6 of the workflow: review security and correctness.

**2. Approving changes to real data and to the code.**
Deleting or merging records, and merging code that AI generated, should need a human's review and approval. My program already asks "Delete this record? (y/n)" for this reason.
*Why:* AI can write code that compiles and looks right but has a subtle bug, like breaking the sorted order that binary search depends on. The developer has to understand the code and decide whether it's correct before it reaches users.

## My plan

| When | What I'd add | Who does what |
| --- | --- | --- |
| Year 1 | Real logins with hashed passwords; AI-generated validation tests run on every change | AI writes test cases; I review security and decide the login design |
| Year 2–3 | Faster name search with an index (from my Assignment 10 plan); AI flags duplicates and bad data on import | AI suggests fixes; admins approve every change to records |
| Year 4–5 | Replace the mock assistant with a live model behind the same `SearchAssistant` boundary | AI interprets requests; C++ code checks permissions and returns only verified records |

## How this follows the development workflow

1. **Define the problem:** finding and maintaining records gets harder as the list grows.
2. **Design the application:** keep `RecordManager` as the single source of truth, with AI around it.
3. **Ask AI for implementation ideas:** for example, how to index names or parse requests.
4. **Write / generate code:** AI can draft code, but I read every line.
5. **Test the code:** AI-generated validation tests, plus my own.
6. **Review security and correctness:** stays with me (human task 1).
7. **Improve the design:** use test results and real usage to decide what to change.
8. **Deploy and monitor:** watch for failed searches and flagged data, and fall back to normal ID search if the AI service is down.

The main idea: AI helps with understanding requests, testing, and spotting problems, but people stay responsible for security and for any change to real data.
