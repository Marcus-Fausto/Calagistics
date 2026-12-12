/* ==================================================================
   Calagistics - Stock Market Analyzer & Portfolio Simulator
   CMSC 18 Final Project - SKELETON / WORK TEMPLATE
   ==================================================================

   HOW TO USE THIS FILE
   --------------------
   1. Every function below exists already: the name, the parameters
      and a comment block that tells you
         PURPOSE : what the function is for
         RECEIVES: its inputs (parameters)
         RETURNS : what to send back
         OUTPUT  : what the screen/file should look like when done
         STEPS   : numbered pseudocode - write the code from these
         MEMBER  : write here WHO implements it (group division)
   2. Unfinished functions print "  [TODO] ..." when called. The
      program COMPILES AND RUNS right now - it just does nothing
      useful yet. That is intentional: keep it compiling after
      every function you finish (the project requires a running
      program at submission).
   3. Two roadmaps below: the BUILD ORDER (linear - for solo or
      small groups) and the PRIORITY LIST + WORK PACKAGES (for
      splitting the TODOs across members). Never mark a function
      DONE until its screens show real data like the sample output.
   4. Only <stdio.h> is allowed. No string.h, stdlib.h, math.h,
      time.h. Everything missing is hand-made in SECTION 2 and 3.
   5. Search this file for "TODO" to always find the next job.

   BUILD ORDER (check off as you finish)
   -------------------------------------
   [ ] 1. SECTION 2 string helpers : myStrLen, myStrCmp, myStrCopy,
          toUpperCase            (needed by almost everything)
   [ ] 2. SECTION 2 nextRandom + dabs
   [ ] 3. SECTION 3 input helpers  : clearInputBuffer, readInt,
          readSymbol              (this IS the "never crash" rule)
   [ ] 4. SECTION 4 initMarket + generateHistory
          (after this, option 6's price list starts showing data)
   [ ] 5. SECTION 5 findStock, findHolding, lastPrice, pctChange
   [ ] 6. SECTION 9 printBanner, printMenu
          (now the program looks like a real program)
   [ ] 7. SECTION 6 showMarketSnapshot, pickStock
   [ ] 8. SECTION 6 drawChart, showHistory
   [ ] 9. SECTION 6 sma, showStats, showSignal
   [ ] 10. SECTION 6 swapInt, showMovers
   [ ] 11. SECTION 7 showPortfolioList, showPortfolio
   [ ] 12. SECTION 7 buyStock, sellStock
   [ ] 13. SECTION 8 exportReport
   [ ] 14. Test pass: bad inputs (letters, unknown ticker, too many
           shares, overselling) - nothing may crash, ever.

   PRIORITY LIST - what MUST come first
   ------------------------------------
   P0 GATE-KEEPERS. Seven small functions block the TESTING of
   everything else. Do these before any other pack, ideally all
   together in the first group session (~1 hour, ~90 lines total):

       clearInputBuffer   -> nothing can read input safely without it
       readInt            -> needs clearInputBuffer; every menu and
                             trade input flows through it
       myStrCmp           -> nothing can look up a ticker without it
       myStrCopy          -> initMarket and buyStock copy strings
       nextRandom         -> no prices without it
       generateHistory    -> needs nextRandom; creates the 30 days
       initMarket         -> needs myStrCopy + generateHistory;
                             no data for ANY screen without it

   After P0, members can WRITE in parallel at any time (the stubs
   keep the file compiling), but a function is only DONE when its
   screen shows real numbers.

   RECOMMENDED WORK PACKAGES (one pack = one member)
   -------------------------------------------------
   PACK 1 THE GATE            = the P0 list above
                              (whole group, session 1)

   PACK 2 LOOKUP & SYMBOLS    toUpperCase, findStock, findHolding,
                              readSymbol, myStrLen
       All ticker-identity logic in one head. readSymbol becomes
       testable the moment findStock lands. Unblocks trading.
       Can start writing during session 1; testing after P0.

   PACK 3 NUMBERS TOOLKIT     dabs, lastPrice, pctChange, sma,
                              swapInt
       Five tiny pure functions - perfect starter pack for the
       least experienced member. Unblocks ALL analysis screens.

   PACK 4 LOOKS DEPARTMENT    printMenu, printBanner, drawChart,
                              pickStock, showMarketSnapshot
       Everything the user SEES. Testable right after P0.

   PACK 5 ANALYSIS            showHistory, showStats, showSignal,
                              showMovers
       All "read prices -> print a conclusion" screens. Start once
       PACK 3 and PACK 4 are merged (they share pickStock,
       pctChange, sma, dabs, swapInt).

   PACK 6 TRADING & MONEY     showPortfolioList, showPortfolio,
                              buyStock, sellStock, exportReport
       The only functions that change cash and holdings, so they
       are built and tested as ONE flow:
       buy -> portfolio -> sell -> export. Give to your strongest
       member(s); write early from the STEPS, finish LAST.

   SUGGESTED TIMELINE
       Session 1 (all together): PACK 1 done - program takes input
                                 and shows real simulated data.
       Meanwhile (parallel):     PACKs 2, 3, 4 - zero waiting
                                 between members.
       Session 2:                PACK 5 (merges PACK 3 + 4 tools).
       Last:                     PACK 6, then the bad-input test
                                 party (BUILD ORDER step 14).
       Solo or pair?             Ignore the packs, follow the
                                 BUILD ORDER instead.

   ALREADY PROVIDED (study them, do not rewrite)
   ---------------------------------------------
   - main()                 : the menu loop backbone
   - printTitle()           : reusable section header
   - all #define constants, both structs, every prototype

   LEGEND: a line starting [TODO] marks a body you must write.
   ================================================================== */

#include <stdio.h>

/* ------------------------------------------------------------------
   SECTION 0: CONFIGURATION CONSTANTS  (already provided)
   Change the values here and the whole program follows.
   ------------------------------------------------------------------ */
#define NUM_STOCKS    8        /* how many simulated companies        */
#define NUM_DAYS     30        /* trading days of price history each  */
#define MAX_HOLDINGS  8        /* max different stocks in portfolio   */
#define START_CASH    10000.00 /* virtual money at start              */
#define MAX_SYM       8        /* ticker buffer size, e.g. "AAPL\0"   */
#define MAX_NAME     20        /* company name buffer size            */
#define CHART_DAYS   15        /* bars shown in the ASCII chart       */
#define CHART_WIDTH  38        /* widest chart bar in characters      */

/* ------------------------------------------------------------------
   SECTION 1: DATA STRUCTURES  (already provided - structure req.)
   ------------------------------------------------------------------ */

/* One company: who it is, how it was configured, and 30 days of
   simulated closing prices.                                        */
struct Stock {
    char   symbol[MAX_SYM];   /* ticker, e.g. "AAPL"                    */
    char   name[MAX_NAME];    /* company name                           */
    double startPrice;        /* price just before day 1                */
    double drift;             /* average daily trend (0.002 = +0.2%/day)*/
    double vol;               /* size of random daily swing (0.02 = 2%) */
    double prices[NUM_DAYS];  /* closing price of each day  (ARRAY req.)*/
};

/* One position the user owns.                                      */
struct Holding {
    char   symbol[MAX_SYM];   /* which stock the user owns              */
    int    shares;            /* how many shares                        */
    double avgCost;           /* average purchase price per share       */
};

/* Catalog row = the "factory settings" of one company. A separate
   small struct keeps the fixed config apart from the 30 generated
   prices.                                                          */
struct StockSeed {
    char   symbol[MAX_SYM];
    char   name[MAX_NAME];
    double startPrice;
    double drift;
    double vol;
};

/* The program's whole "database" - plain global arrays. */
struct Stock   stocks[NUM_STOCKS];
struct Holding holdings[MAX_HOLDINGS];
int            holdingCount = 0;      /* how many positions are open */
double         cash         = START_CASH;
int            firstDay     = 1;      /* day number of prices[0]     */

/* Fixed random seed = today's date. Same seed -> same 30 days of
   prices on every run -> the video demo is repeatable.             */
unsigned long rngState = 20261127UL;

/* ------------------------------------------------------------------
   FUNCTION PROTOTYPES  (already provided - do not remove)
   ------------------------------------------------------------------ */
int    nextRandom(int limit);
double dabs(double x);
int    myStrLen(const char *s);
int    myStrCmp(const char *a, const char *b);
void   myStrCopy(char *dest, const char *src);
void   toUpperCase(char *s);
void   clearInputBuffer(void);
int    readInt(const char *prompt, int min, int max);
void   readSymbol(const char *prompt, char *out);
double lastPrice(const struct Stock *s);
double pctChange(const struct Stock *s, int days);
double sma(const struct Stock *s, int window);
double nextPrice(const struct Stock *s, double price);
void   nextTradingDay(void);
void   generateHistory(struct Stock *s);
void   initMarket(void);
struct Stock *findStock(const char *sym);
int    findHolding(const char *sym);
void   printTitle(const char *title);
void   showMarketSnapshot(void);
struct Stock *pickStock(void);
void   drawChart(const struct Stock *s);
void   showHistory(void);
void   showStats(void);
void   showSignal(void);
void   swapInt(int *a, int *b);
void   showMovers(void);
void   showPortfolioList(void);
void   showPortfolio(void);
void   buyStock(void);
void   sellStock(void);
void   exportReport(void);
void   printMenu(void);
void   printBanner(void);

/* ==================================================================
   SECTION 2: TINY "LIBRARY" FUNCTIONS  -  build these FIRST
   (stdio.h only, so strlen/strcmp/strcpy/fabs/rand are hand-made)
   ================================================================== */

/* FUNCTION: dabs
   PURPOSE : absolute value of a double (math.h's fabs is forbidden)
   RECEIVES: x - any double
   RETURNS : x if x >= 0, otherwise -x
   OUTPUT  : none
   STEPS   :
     1. if (x < 0.0) return -x;
     2. otherwise return x;
   USED BY : showStats (volatility needs |daily change|)
   MEMBER  : ______________
   ------------------------------------------------------------------ */
double dabs(double x)
{
    if (x < 0.0) return -x;
    return x;
}

/* FUNCTION: myStrLen
   PURPOSE : length of a string (string.h's strlen is forbidden)
   RECEIVES: s - a '\0'-terminated string
   RETURNS : how many characters before the '\0'
   OUTPUT  : none
   STEPS   :
     1. set count = 0
     2. while (s[count] != '\0') add 1 to count
     3. return count
   MEMBER  : ______________
   ------------------------------------------------------------------ */
int myStrLen(const char *s)
{
    int count = 0;
    while (s[count] != '\0') count++;
    return count;
}

/* FUNCTION: myStrCmp
   PURPOSE : compare two strings (string.h's strcmp is forbidden).
             This is what makes ticker lookup possible.
   RECEIVES: a, b - two strings, e.g. "AAPL" and user input
   RETURNS : 0 when the strings are EQUAL, non-zero otherwise
   OUTPUT  : none
   STEPS   :
     1. walk both pointers forward while (*a != '\0' AND *a == *b)
     2. return (int)((unsigned char)*a - (unsigned char)*b);
        (at the first mismatch - or at both '\0' - this is 0 iff equal)
   USED BY : findStock, findHolding
   MEMBER  : ______________
   ------------------------------------------------------------------ */
int myStrCmp(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) { a++; b++; }
    return (int)((unsigned char)*a - (unsigned char)*b);
}

/* FUNCTION: myStrCopy
   PURPOSE : copy a string (string.h's strcpy is forbidden)
   RECEIVES: dest - buffer big enough to hold src (incl. '\0')
             src  - the string to copy
   RETURNS : nothing (dest holds the copy afterwards)
   OUTPUT  : none
   STEPS   :
     1. classic pointer trick:
        while ((*dest = *src) != '\0') { dest++; src++; }
        (the copy assignment IS the loop condition; it stops right
         after the '\0' has been copied)
   USED BY : buyStock (opening a position), initMarket
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void myStrCopy(char *dest, const char *src)
{
    while ((*dest = *src) != '\0') { dest++; src++; }
}

/* FUNCTION: toUpperCase
   PURPOSE : force a ticker to capital letters so "aapl" matches
             "AAPL". Called by readSymbol on every input.
   RECEIVES: s - the string to modify IN PLACE (note: char * not const)
   RETURNS : nothing
   OUTPUT  : none
   STEPS   :
     1. for each character s[i] until '\0':
        if it is between 'a' and 'z', subtract 32 ('a'(97)-32='A'(65))
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void toUpperCase(char *s)
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'a' && s[i] <= 'z') s[i] -= 32;
}

/* FUNCTION: nextRandom
   PURPOSE : pseudo-random whole number 0 .. limit-1, hand-made
             because stdlib.h's rand() is forbidden.
             Linear congruential generator - the same classic idea
             the C standard library uses: state = (state*a + c) mod m.
   RECEIVES: limit - exclusive upper bound (must be >= 1)
   RETURNS : a number in 0 .. limit-1
   OUTPUT  : none
   GLOBALS : updates rngState (seeded once, fixed value)
   STEPS   :
     1. rngState = (rngState * 1103515245UL + 12345UL) % 2147483648UL;
     2. return (int)((rngState / 65536UL) % (unsigned long)limit);
        (dividing by 65536 first discards the least-random low bits)
   WHY FIXED SEED: same prices every run -> repeatable video demo
   USED BY : generateHistory
   MEMBER  : ______________
   ------------------------------------------------------------------ */
int nextRandom(int limit)
{
    rngState = (rngState * 1103515245UL + 12345UL) % 2147483648UL;
    return (int)((rngState / 65536UL) % (unsigned long)limit);
}

/* ==================================================================
   SECTION 3: SAFE INPUT HELPERS  -  the "never crash" requirement
   THE RULE: check scanf's RETURN VALUE, flush the line, re-ask.
   ================================================================== */

/* FUNCTION: clearInputBuffer
   PURPOSE : throw away the rest of the current input line so one
             bad value can never poison the next scanf() call.
   RECEIVES: nothing
   RETURNS : nothing
   OUTPUT  : none
   STEPS   :
     1. int c;
     2. while ((c = getchar()) != '\n' && c != EOF) { }
        (empty body on purpose - we only want to consume characters)
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* FUNCTION: readInt
   PURPOSE : ask until the user gives a valid whole number inside
             [min, max]. THIS is the function that makes the whole
             program crash-proof: scanf returning anything other
             than 1 means "not a number" -> flush and re-ask.
   RECEIVES: prompt - text to show, e.g. "  Select option: "
             min, max - accepted range
   RETURNS : the first valid value typed
   OUTPUT (example dialog):
     Select option: abc
       [!] Please enter a whole number from 0 to 9.
     Select option: 99
       [!] Please enter a whole number from 0 to 9.
     Select option: 1
   STEPS   :
     1. loop forever:
        a. printf("%s", prompt);
        b. if (scanf("%d", &value) == 1 AND value in [min,max])
              clearInputBuffer(); return value;
        c. otherwise: clearInputBuffer();
           printf("  [!] Please enter a whole number from %d to %d.\n", min, max);
   NOTE    : until this is implemented the stub returns min, which
             at the main menu means "0 = Exit". Implement it early!
   USED BY : main menu, pickStock, buyStock, sellStock
   MEMBER  : ______________
   ------------------------------------------------------------------ */
int readInt(const char *prompt, int min, int max)
{
    int value, result, c, extra;

    while (1) {
        printf("%s", prompt);
        result = scanf("%d", &value);
        if (result == EOF) return min;      /* input closed */

        /* anything but spaces after the number makes it invalid */
        extra = 0;
        while ((c = getchar()) != '\n' && c != EOF)
            if (c != ' ' && c != '\t' && c != '\r') extra = 1;

        if (result == 1 && !extra && value >= min && value <= max)
            return value;
        printf("  [!] Please enter a whole number from %d to %d.\n", min, max);
    }
}

/* FUNCTION: readSymbol
   PURPOSE : ask until the user types a ticker that EXISTS in the
             market. Uppercases the input first so typing in lower
             case still works.
   RECEIVES: prompt - e.g. "  Ticker to BUY           : "
             out    - char buffer (size MAX_SYM) to fill
   RETURNS : nothing (out holds the validated ticker afterwards)
   OUTPUT (example dialog):
     Ticker to BUY: zzz
       [!] Unknown ticker "ZZZ". (See the price list shown above.)
     Ticker to BUY: nvda            (accepted, stored as "NVDA")
   STEPS   :
     1. loop until valid:
        a. printf("%s", prompt);
        b. scanf("%7s", out);          %7s = buffer-safe width
        c. clearInputBuffer();
        d. toUpperCase(out);
        e. if findStock(out) is not NULL -> done
           else printf the unknown-ticker message shown above
   USED BY : buyStock, sellStock
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void readSymbol(const char *prompt, char *out)
{
    while (1) {
        printf("%s", prompt);
        if (scanf("%7s", out) != 1) {       /* input closed */
            out[0] = '\0';
            return;
        }
        clearInputBuffer();
        toUpperCase(out);
        if (findStock(out) != NULL) return;
        printf("  [!] Unknown ticker \"%s\". (See the price list shown above.)\n", out);
    }
}

/* ==================================================================
   SECTION 4: MARKET DATA - SIMULATION (the "big data" source)
   ================================================================== */

/* FUNCTION: lastPrice
   PURPOSE : most recent closing price of a stock - THE price used
             for every trade and every portfolio valuation.
   RECEIVES: s - pointer to a Stock
   RETURNS : s->prices[NUM_DAYS - 1]
   OUTPUT  : none
   MEMBER  : ______________
   ------------------------------------------------------------------ */
double lastPrice(const struct Stock *s)
{
    return s->prices[NUM_DAYS - 1];
}

/* FUNCTION: pctChange
   PURPOSE : percentage change between the close 'days' days ago
             and today.  days = 1 -> daily change, days = 29 -> the
             whole 30-day trend (used by snapshot, movers, stats).
   RECEIVES: s - pointer to a Stock; days - lookback (1..NUM_DAYS-1)
   RETURNS : (now - old) / old * 100.0   (old = prices[NUM_DAYS-1-days])
   OUTPUT  : none
   WHY NO /0 GUARD NEEDED: generateHistory floors prices at 1.00,
             so 'old' can never be zero.
   MEMBER  : ______________
   ------------------------------------------------------------------ */
double pctChange(const struct Stock *s, int days)
{
    double old = s->prices[NUM_DAYS - 1 - days];
    return (lastPrice(s) - old) / old * 100.0;
}

/* FUNCTION: sma
   PURPOSE : simple moving average of the last 'window' closes.
             Comparing a short SMA to a long SMA is a real (simple)
             technique traders use - this powers the trend signal.
   RECEIVES: s - pointer to a Stock; window - e.g. 7 or 15
   RETURNS : average of prices[NUM_DAYS-window] .. prices[NUM_DAYS-1]
   OUTPUT  : none
   STEPS   :
     1. sum = 0; for d from NUM_DAYS - window to NUM_DAYS - 1: sum += prices[d]
     2. return sum / (double)window
   MEMBER  : ______________
   ------------------------------------------------------------------ */
double sma(const struct Stock *s, int window)
{
    double sum = 0.0;
    int d;
    for (d = NUM_DAYS - window; d < NUM_DAYS; d++) sum += s->prices[d];
    return sum / (double)window;
}

/* FUNCTION: generateHistory
   PURPOSE : fill ONE stock's 30 prices with a random walk - this
             is the "big data" generator of the project.
   RECEIVES: s - pointer to a Stock whose symbol/name/startPrice/
             drift/vol fields are already filled in
   RETURNS : nothing (s->prices[0..29] filled afterwards)
   STEPS   :
     1. price = s->startPrice
     2. for d = 0 .. NUM_DAYS-1:
        a. shock = ((double)nextRandom(2001) - 1000.0) / 1000.0   (-1..+1)
        b. move  = s->drift + shock * s->vol
        c. price = price * (1.0 + move)
        d. if price < 1.0, set price = 1.0        (safety floor)
        e. s->prices[d] = price
   NOTE    : 8 stocks x 30 days = 240 data points; the report can
             frame the program as bulk-data analysis of these.
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void generateHistory(struct Stock *s)
{
    double price = s->startPrice;
    int d;

    for (d = 0; d < NUM_DAYS; d++) {
        price = nextPrice(s, price);
        s->prices[d] = price;
    }
}

/* FUNCTION: nextPrice
   Computes the next closing price from the previous one: the stock's
   average trend (drift) plus a random swing between -vol and +vol.
   The price never goes below 1.00.                                 */
double nextPrice(const struct Stock *s, double price)
{
    double shock = ((double)nextRandom(2001) - 1000.0) / 1000.0;

    price = price * (1.0 + s->drift + shock * s->vol);
    if (price < 1.0) price = 1.0;
    return price;
}

/* FUNCTION: nextTradingDay
   Menu option 10. For every stock, drops the oldest price, shifts
   the rest one place left and adds a new closing price at the end,
   so the arrays always hold the latest 30 days.                    */
void nextTradingDay(void)
{
    int i, d;

    for (i = 0; i < NUM_STOCKS; i++) {
        double price = nextPrice(&stocks[i], lastPrice(&stocks[i]));

        for (d = 0; d < NUM_DAYS - 1; d++)
            stocks[i].prices[d] = stocks[i].prices[d + 1];
        stocks[i].prices[NUM_DAYS - 1] = price;
    }
    firstDay++;

    printf("\n  >> The market moved to Day %d.\n", firstDay + NUM_DAYS - 1);
    showMarketSnapshot();
    if (holdingCount > 0) showPortfolio();
}

/* FUNCTION: initMarket
   PURPOSE : create the 8 companies from the catalog below and call
             generateHistory for each. Run ONCE from main().
   RECEIVES: nothing (fills the global stocks[] array)
   RETURNS : nothing
   STEPS   :
     1. fill a local struct StockSeed catalog[NUM_STOCKS] with:
          AAPL Apple     230.00  drift +0.0015  vol 0.012
          MSFT Microsoft 430.00  drift +0.0010  vol 0.010
          NVDA NVIDIA    140.00  drift +0.0030  vol 0.025
          GOGL Alphabet  175.00  drift +0.0008  vol 0.014
          AMZN Amazon    200.00  drift -0.0010  vol 0.016
          TSLA Tesla     250.00  drift +0.0020  vol 0.035
          META Meta      580.00  drift -0.0020  vol 0.018
          AMD  AMD       160.00  drift +0.0005  vol 0.022
        (two negative drifts guarantee real gainers AND losers)
     2. for each i: copy symbol and name with myStrCopy, copy the
        three doubles directly, then generateHistory(&stocks[i])
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void initMarket(void)
{
    struct StockSeed catalog[NUM_STOCKS] = {
        {"AAPL", "Apple",     230.00,  0.0015, 0.012},
        {"MSFT", "Microsoft", 430.00,  0.0010, 0.010},
        {"NVDA", "NVIDIA",    140.00,  0.0030, 0.025},
        {"GOGL", "Alphabet",  175.00,  0.0008, 0.014},
        {"AMZN", "Amazon",    200.00, -0.0010, 0.016},
        {"TSLA", "Tesla",     250.00,  0.0020, 0.035},
        {"META", "Meta",      580.00, -0.0020, 0.018},
        {"AMD",  "AMD",       160.00,  0.0005, 0.022}
    };
    int i;

    for (i = 0; i < NUM_STOCKS; i++) {
        myStrCopy(stocks[i].symbol, catalog[i].symbol);
        myStrCopy(stocks[i].name, catalog[i].name);
        stocks[i].startPrice = catalog[i].startPrice;
        stocks[i].drift = catalog[i].drift;
        stocks[i].vol = catalog[i].vol;
        generateHistory(&stocks[i]);
    }
}

/* ==================================================================
   SECTION 5: SEARCH HELPERS
   ================================================================== */

/* FUNCTION: findStock
   PURPOSE : look up a stock by ticker in the market.
   RECEIVES: sym - ticker to find (already uppercase)
   RETURNS : ADDRESS of the matching struct Stock (a pointer!),
             or NULL if not found. NULL is what readSymbol checks.
   STEPS   :
     1. for i = 0 .. NUM_STOCKS-1:
        if myStrCmp(stocks[i].symbol, sym) == 0 -> return &stocks[i]
     2. after the loop: return NULL
   MEMBER  : ______________
   ------------------------------------------------------------------ */
struct Stock *findStock(const char *sym)
{
    int i;
    for (i = 0; i < NUM_STOCKS; i++)
        if (myStrCmp(stocks[i].symbol, sym) == 0) return &stocks[i];
    return NULL;
}

/* FUNCTION: findHolding
   PURPOSE : look up a ticker in the user's PORTFOLIO.
   RECEIVES: sym - ticker to find
   RETURNS : array index into holdings[] if owned, otherwise -1
             (a different "not found" style than findStock on
              purpose: buy needs the ADDRESS, sell needs the INDEX)
   STEPS   :
     1. for i = 0 .. holdingCount-1:
        if myStrCmp(holdings[i].symbol, sym) == 0 -> return i
     2. after the loop: return -1
   MEMBER  : ______________
   ------------------------------------------------------------------ */
int findHolding(const char *sym)
{
    int i;
    for (i = 0; i < holdingCount; i++)
        if (myStrCmp(holdings[i].symbol, sym) == 0) return i;
    return -1;
}

/* ==================================================================
   SECTION 6: VIEW / ANALYSIS FEATURES (menu options 1-5)
   ================================================================== */

/* ALREADY PROVIDED - free reusable header for every screen. */
void printTitle(const char *title)
{
    printf("\n--------------- %s ---------------\n", title);
}

/* FUNCTION: showMarketSnapshot
   PURPOSE : menu option 1. One-line status of the whole market.
             Also printed by buyStock so prices are visible when
             ordering.
   RECEIVES: nothing (reads global stocks[])
   RETURNS : nothing
   OUTPUT (exact target):
     --------------- MARKET SNAPSHOT (Day 30 close) ---------------
       TICKER COMPANY            LAST($)       1D%      30D%
       AAPL   Apple               235.40    -0.39%    +2.85%
       TSLA   Tesla               222.46    +1.40%    -8.02%
       (one row per stock)
   STEPS   :
     1. printTitle("MARKET SNAPSHOT (Day 30 close)")
     2. print column header:
        "  %-6s %-14s %11s %9s %9s\n" with TICKER COMPANY LAST($) 1D% 30D%
     3. for each stock print:
        "  %-6s %-14s %11.2f %+8.2f%% %+8.2f%%\n"
        with symbol, name, lastPrice, pctChange(s,1), pctChange(s,29)
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void showMarketSnapshot(void)
{
    int i;

    printf("\n--------------- MARKET SNAPSHOT (Day %d close) ---------------\n",
           firstDay + NUM_DAYS - 1);
    printf("  %-6s %-14s %11s %9s %9s\n",
           "TICKER", "COMPANY", "LAST(PHP)", "1D%", "30D%");
    for (i = 0; i < NUM_STOCKS; i++)
        printf("  %-6s %-14s %11.2f %+8.2f%% %+8.2f%%\n",
               stocks[i].symbol, stocks[i].name, lastPrice(&stocks[i]),
               pctChange(&stocks[i], 1), pctChange(&stocks[i], NUM_DAYS - 1));
}

/* FUNCTION: pickStock
   PURPOSE : shared helper - let the user choose one stock by
             NUMBER instead of typing a ticker (fast for options
             2/3/4). Returns a POINTER so the big struct is never
             copied around.
   RECEIVES: nothing
   RETURNS : address of the chosen stocks[] element
   OUTPUT (example):
       No.    Company            Ticker
       1      Apple                AAPL
       ...
       Choose a stock (number): 2
   STEPS   :
     1. print "  %-6s %-16s %8s\n" header: No. Company Ticker
     2. loop stocks: print "  %-6d %-16s %8s\n" with i+1, name, symbol
     3. pick = readInt("  Choose a stock (number): ", 1, NUM_STOCKS)
     4. return &stocks[pick - 1]
   MEMBER  : ______________
   ------------------------------------------------------------------ */
struct Stock *pickStock(void)
{
    int i, pick;

    printf("\n  %-6s %-16s %8s\n", "No.", "Company", "Ticker");
    for (i = 0; i < NUM_STOCKS; i++)
        printf("  %-6d %-16s %8s\n", i + 1, stocks[i].name, stocks[i].symbol);
    pick = readInt("  Choose a stock (number): ", 1, NUM_STOCKS);
    return &stocks[pick - 1];
}

/* FUNCTION: drawChart
   PURPOSE : the "creative output" centerpiece (rubric: Output
             Creativity). One ASCII bar per day for the last
             CHART_DAYS days; bar length = where the price sits
             between the window's low and high.
   RECEIVES: s - pointer to a Stock
   RETURNS : nothing
   OUTPUT (example):
     CHART: last 15 trading days (range 225.73 to 236.33, each # ~ price level)

     D16   228.83 |############
     D22   225.73 |#
     D28   236.17 |######################################
     D30   235.40 |###################################
   STEPS   :
     1. start = NUM_DAYS - CHART_DAYS
     2. lo = hi = prices[start]; loop the window: track true lo and hi
     3. span = hi - lo; if span < 0.01 set span = 0.01  (no /0)
     4. print the "CHART: last ... (range ... )" line
     5. for each day in window:
        bar = (int)(((price - lo) / span) * CHART_WIDTH) + 1;
        print "  D%02d %8.2f |" then putchar('#') bar times, then newline
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void drawChart(const struct Stock *s)
{
    int start = NUM_DAYS - CHART_DAYS;
    double lo = s->prices[start], hi = s->prices[start], span;
    int d, i, bar;

    for (d = start; d < NUM_DAYS; d++) {
        if (s->prices[d] < lo) lo = s->prices[d];
        if (s->prices[d] > hi) hi = s->prices[d];
    }
    span = hi - lo;
    if (span < 0.01) span = 0.01;

    printf("\n  CHART: last %d trading days (range %.2f to %.2f, each # ~ price level)\n\n",
           CHART_DAYS, lo, hi);
    for (d = start; d < NUM_DAYS; d++) {
        bar = (int)(((s->prices[d] - lo) / span) * CHART_WIDTH) + 1;
        printf("  D%02d %8.2f |", firstDay + d, s->prices[d]);
        for (i = 0; i < bar; i++) putchar('#');
        putchar('\n');
    }
}

/* FUNCTION: showHistory
   PURPOSE : menu option 2. Full 30-day price table plus the chart.
   RECEIVES: nothing (asks the user which stock)
   RETURNS : nothing
   OUTPUT (example):
     --------------- PRICE HISTORY ---------------
       Apple (AAPL) - all 30 closing prices:

       D01:  228.88  D02:  227.98  D03:  228.75
       ... (3 prices per row, 10 rows)
     (then the drawChart output)
   STEPS   :
     1. s = pickStock()
     2. printTitle("PRICE HISTORY")
     3. print "  %s (%s) - last %d closing prices:\n\n" with name, symbol, NUM_DAYS
     4. loop d = 0..29: print "  D%02d:%8.2f"; every 3rd one, print "\n"
     5. drawChart(s)
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void showHistory(void)
{
    struct Stock *s = pickStock();
    int d;

    printTitle("PRICE HISTORY");
    printf("  %s (%s) - last %d closing prices:\n\n", s->name, s->symbol, NUM_DAYS);
    for (d = 0; d < NUM_DAYS; d++) {
        printf("  D%02d:%8.2f", firstDay + d, s->prices[d]);
        if ((d + 1) % 3 == 0) printf("\n");
    }
    drawChart(s);
}

/* FUNCTION: showStats
   PURPOSE : menu option 3. Descriptive statistics for one stock
             plus a plain-language verdict (selection showcase).
   RECEIVES: nothing (asks the user which stock)
   RETURNS : nothing
   OUTPUT (exact target, values will match the market):
     --------------- 30-DAY STATISTICS ---------------
       Stock           : Microsoft (MSFT)
       Average price   :     456.04
       Highest close   :     472.55  (Day 29)
       Lowest close    :     433.72  (Day 1)
       Avg daily swing :      0.51%  (volatility)
       30-day trend    :     +8.09%
       Verdict         : Steady uptrend
       Risk note       : Normal volatility.
   STEPS   :
     1. s = pickStock()
     2. one loop over all days: sum prices; track highest + its day,
        lowest + its day  (day = index + 1)
     3. avg = sum / NUM_DAYS
     4. second loop d = 1..29: swing += dabs( (p[d]-p[d-1]) / p[d-1] ) * 100
        volPct = swing / (NUM_DAYS - 1)
     5. trend = pctChange(s, NUM_DAYS - 1)
     6. print all 6 lines exactly like the target above
     7. verdict ladder:
        trend > 10  -> "STRONG UPTREND"
        trend > 2   -> "Steady uptrend"
        trend >= -2 -> "Sideways / flat"
        trend >= -10-> "Downtrend"
        else        -> "STRONG DOWNTREND"
     8. risk note: volPct > 3.0 -> "HIGH volatility - large daily swings."
        otherwise -> "Normal volatility."
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void showStats(void)
{
    struct Stock *s = pickStock();
    double sum = 0.0, swing = 0.0, high, low, avg, volPct, trend;
    int d, highDay = firstDay, lowDay = firstDay;
    const char *verdict;

    high = low = s->prices[0];
    for (d = 0; d < NUM_DAYS; d++) {
        sum += s->prices[d];
        if (s->prices[d] > high) { high = s->prices[d]; highDay = firstDay + d; }
        if (s->prices[d] < low)  { low  = s->prices[d]; lowDay  = firstDay + d; }
    }
    avg = sum / NUM_DAYS;
    for (d = 1; d < NUM_DAYS; d++)
        swing += dabs((s->prices[d] - s->prices[d - 1]) / s->prices[d - 1]) * 100.0;
    volPct = swing / (NUM_DAYS - 1);
    trend = pctChange(s, NUM_DAYS - 1);

    if (trend > 10.0)        verdict = "STRONG UPTREND";
    else if (trend > 2.0)    verdict = "Steady uptrend";
    else if (trend >= -2.0)  verdict = "Sideways / flat";
    else if (trend >= -10.0) verdict = "Downtrend";
    else                     verdict = "STRONG DOWNTREND";

    printTitle("30-DAY STATISTICS");
    printf("  Stock           : %s (%s)\n", s->name, s->symbol);
    printf("  Average price   : %10.2f\n", avg);
    printf("  Highest close   : %10.2f  (Day %d)\n", high, highDay);
    printf("  Lowest close    : %10.2f  (Day %d)\n", low, lowDay);
    printf("  Avg daily swing : %9.2f%%  (volatility)\n", volPct);
    printf("  30-day trend    : %+9.2f%%\n", trend);
    printf("  Verdict         : %s\n", verdict);
    printf("  Risk note       : %s\n", volPct > 3.0
           ? "HIGH volatility - large daily swings." : "Normal volatility.");
}

/* FUNCTION: showSignal
   PURPOSE : menu option 4. Compare a fast 7-day SMA with a slow
             15-day SMA and print a BULLISH/BEARISH/NEUTRAL signal.
             This is the "real algorithm" star of the report.
   RECEIVES: nothing (asks the user which stock)
   RETURNS : nothing
   OUTPUT (example):
     --------------- TREND SIGNAL (moving averages) ---------------
       7-day average  :     138.07  (fast line)
       15-day average :     137.98  (slow line)
       Latest close   :     138.95

       >> SIGNAL: BULLISH - short trend above long trend.
       >> Price is ABOVE its 7-day average (short-term strength).
   STEPS   :
     1. s = pickStock(); fast = sma(s, 7); slow = sma(s, 15); now = lastPrice(s)
     2. printTitle("TREND SIGNAL (moving averages)")
     3. print the three lines as in the example
     4. if fast > slow -> ">> SIGNAL: BULLISH - short trend above long trend."
        else if fast < slow -> ">> SIGNAL: BEARISH - short trend below long trend."
        else -> ">> SIGNAL: NEUTRAL - averages are equal."
     5. if now > fast -> ">> Price is ABOVE its 7-day average (short-term strength)."
        else -> ">> Price is BELOW its 7-day average (short-term weakness)."
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void showSignal(void)
{
    struct Stock *s = pickStock();
    double fast = sma(s, 7), slow = sma(s, 15), now = lastPrice(s);

    printTitle("TREND SIGNAL (moving averages)");
    printf("  7-day average  : %10.2f  (fast line)\n", fast);
    printf("  15-day average : %10.2f  (slow line)\n", slow);
    printf("  Latest close   : %10.2f\n\n", now);

    if (fast > slow)
        printf("  >> SIGNAL: BULLISH - short trend above long trend.\n");
    else if (fast < slow)
        printf("  >> SIGNAL: BEARISH - short trend below long trend.\n");
    else
        printf("  >> SIGNAL: NEUTRAL - averages are equal.\n");

    if (now > fast)
        printf("  >> Price is ABOVE its 7-day average (short-term strength).\n");
    else
        printf("  >> Price is BELOW its 7-day average (short-term weakness).\n");
}

/* FUNCTION: swapInt
   PURPOSE : swap two ints THROUGH POINTERS. showMovers sorts an
             index array, and this is the explicit pointer demo:
             C copies arguments, so without int* the swap would
             never reach the caller.
   RECEIVES: a, b - addresses of two ints
   RETURNS : nothing (caller's variables are swapped)
   STEPS   :
     1. t = *a; 2. *a = *b; 3. *b = t;
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void swapInt(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

/* FUNCTION: showMovers
   PURPOSE : menu option 5. Rank all stocks by 30-day change with
             BUBBLE SORT (sorting an array = repetition showcase).
             Sorts an INDEX array so stocks[] itself stays in its
             original order - sorting pointers/indices, not data.
   RECEIVES: nothing
   RETURNS : nothing
   OUTPUT (exact target, values will match the market):
     --------------- TOP MOVERS (30-day change) ---------------
       TOP GAINERS:
        1. MSFT   Microsoft        +8.09%
        2. AAPL   Apple            +2.85%
        3. AMZN   Amazon           +1.53%
       TOP LOSERS:
        1. META   Meta            -12.78%
        2. TSLA   Tesla            -8.02%
        3. AMD    AMD              -5.83%
   STEPS   :
     1. int order[NUM_STOCKS]; order[i] = i  (identity 0,1,2,...)
     2. bubble sort DESCENDING by pctChange(&stocks[order[j]], NUM_DAYS-1):
        for i = 0 .. NUM_STOCKS-2
          for j = 0 .. NUM_STOCKS-2-i
            if change(order[j]) < change(order[j+1]) -> swapInt(&order[j], &order[j+1])
     3. printTitle("TOP MOVERS (30-day change)")
     4. gainers: for k = 0..2 -> i = order[k]; print
        "   %d. %-6s %-14s %+7.2f%%\n" with k+1, symbol, name, change
     5. losers: for k = 0..2 -> i = order[NUM_STOCKS-1-k]; same format
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void showMovers(void)
{
    int order[NUM_STOCKS];
    int i, j, k;

    for (i = 0; i < NUM_STOCKS; i++) order[i] = i;
    for (i = 0; i < NUM_STOCKS - 1; i++)
        for (j = 0; j < NUM_STOCKS - 1 - i; j++)
            if (pctChange(&stocks[order[j]], NUM_DAYS - 1) <
                pctChange(&stocks[order[j + 1]], NUM_DAYS - 1))
                swapInt(&order[j], &order[j + 1]);

    printTitle("TOP MOVERS (30-day change)");
    printf("  TOP GAINERS:\n");
    for (k = 0; k < 3; k++) {
        i = order[k];
        printf("   %d. %-6s %-14s %+7.2f%%\n", k + 1, stocks[i].symbol,
               stocks[i].name, pctChange(&stocks[i], NUM_DAYS - 1));
    }
    printf("  TOP LOSERS:\n");
    for (k = 0; k < 3; k++) {
        i = order[NUM_STOCKS - 1 - k];
        printf("   %d. %-6s %-14s %+7.2f%%\n", k + 1, stocks[i].symbol,
               stocks[i].name, pctChange(&stocks[i], NUM_DAYS - 1));
    }
}

/* ==================================================================
   SECTION 7: TRADING FEATURES (menu options 6-8)
   ================================================================== */

/* FUNCTION: showPortfolioList
   PURPOSE : small helper for the Buy/Sell screens: list the open
             positions and the cash, so the user can decide.
   RECEIVES: nothing
   RETURNS : nothing
   OUTPUT (example):
       Your current positions:
        - NVDA     10 shares, avg cost    138.95
        Cash available: 8610.49
       (when empty it prints "(none)" instead of a position)
   STEPS   :
     1. print "\n  Your current positions:\n"
     2. if holdingCount == 0 print "   (none)\n"
     3. loop holdings: print "   - %-6s %4d shares, avg cost %9.2f\n"
     4. print "   Cash available: %.2f\n\n" with cash
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void showPortfolioList(void)
{
    int i;

    printf("\n  Your current positions:\n");
    if (holdingCount == 0) printf("   (none)\n");
    for (i = 0; i < holdingCount; i++)
        printf("   - %-6s %4d shares, avg cost %9.2f\n",
               holdings[i].symbol, holdings[i].shares, holdings[i].avgCost);
    printf("   Cash available: PHP %.2f\n\n", cash);
}

/* FUNCTION: showPortfolio
   PURPOSE : menu option 8. Full portfolio table with per-position
             and overall profit/loss.
   RECEIVES: nothing
   RETURNS : nothing
   OUTPUT (exact target):
     --------------- MY PORTFOLIO ---------------
       Cash on hand :    10000.00

       TICKER  SHARES   AVG COST       LAST     VALUE($)      P/L($)
       NVDA        10     138.95     138.95      1389.51       +0.00

       Invested value :    1389.51
       Total equity   :   10000.00  (cash + shares)
       Session P/L    :      +0.00  vs starting 10000.00
     (with no positions: "No shares yet. Use menu option 6 (Buy)
      to start." plus the equity line)
   STEPS   :
     1. printTitle("MY PORTFOLIO"); print cash line
     2. if holdingCount == 0: print the two hint lines and return
     3. print header "  %-6s %7s %10s %10s %12s %11s\n"
        TICKER SHARES AVG COST LAST VALUE($) P/L($)
     4. loop holdings: s = findStock(symbol); price = lastPrice(s);
        value = price * shares; pl = (price - avgCost) * shares;
        invested += value;
        print "  %-6s %7d %10.2f %10.2f %12.2f %+11.2f\n"
     5. print invested, equity = cash + invested, and
        session P/L = equity - START_CASH (with %+10.2f)
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void showPortfolio(void)
{
    double invested = 0.0, equity, session;
    int i;

    printTitle("MY PORTFOLIO");
    printf("  Cash on hand : %10.2f\n\n", cash);
    if (holdingCount == 0) {
        printf("  No shares yet. Use menu option 6 (Buy) to start.\n");
        printf("  Total equity : %10.2f\n", cash);
        return;
    }
    printf("  %-6s %7s %10s %10s %12s %11s\n",
           "TICKER", "SHARES", "AVG COST", "LAST", "VALUE(PHP)", "P/L(PHP)");
    for (i = 0; i < holdingCount; i++) {
        double price = lastPrice(findStock(holdings[i].symbol));
        double value = price * holdings[i].shares;
        double pl = (price - holdings[i].avgCost) * holdings[i].shares;
        if (dabs(pl) < 0.005) pl = 0.0;      /* avoid printing -0.00 */
        invested += value;
        printf("  %-6s %7d %10.2f %10.2f %12.2f %+11.2f\n", holdings[i].symbol,
               holdings[i].shares, holdings[i].avgCost, price, value, pl);
    }
    equity = cash + invested;
    session = equity - START_CASH;
    if (dabs(session) < 0.005) session = 0.0;
    printf("\n  Invested value : %10.2f\n", invested);
    printf("  Total equity   : %10.2f  (cash + shares)\n", equity);
    printf("  Session P/L    : %+10.2f  vs starting %.2f\n", session, START_CASH);
}

/* FUNCTION: buyStock
   PURPOSE : menu option 6. Buy shares with FULL validation.
             Order of checks matters: ticker exists -> shares valid
             -> enough cash -> portfolio capacity. Only after ALL
             checks pass is any money touched, so a rejected order
             changes nothing.
   RECEIVES: nothing (all input read interactively)
   RETURNS : nothing (updates globals: cash, holdings, holdingCount)
   OUTPUT (exact target):
     (snapshot table first)
       Ticker to BUY           : NVDA
       How many shares (1-9999): 10
       Order check: 10 x NVDA @ 138.95 = 1389.51  (cash: 10000.00)
       ------------------------------------------------
        PURCHASE COMPLETE
        Bought   : 10 x NVDA @ 138.95 = 1389.51
        Position : 10 shares, avg cost 138.95
        Cash left: 8610.49
       ------------------------------------------------
     rejection line when short on cash:
       [X] REJECTED - not enough cash. Need 46878.80, you have 10000.00.
   STEPS   :
     1. showMarketSnapshot()
     2. readSymbol("\n  Ticker to BUY           : ", sym)
     3. s = findStock(sym); shares = readInt("  How many shares (1-9999): ", 1, 9999)
     4. price = lastPrice(s); cost = price * (double)shares
     5. print "  Order check: %d x %s @ %.2f = %.2f  (cash: %.2f)\n"
     6. if cost > cash -> print REJECTED line (see above) and return
     7. idx = findHolding(sym)
        - if idx < 0 and holdingCount >= MAX_HOLDINGS -> print
          "  [X] REJECTED - portfolio full (%d tickers max).\n" and return
        - if idx < 0: open a new slot: idx = holdingCount++;
          myStrCopy(holdings[idx].symbol, sym); shares = 0; avgCost = 0.0
     8. h = &holdings[idx]
        weighted average cost:
        h->avgCost = (h->avgCost * h->shares + cost) / (h->shares + shares)
        h->shares += shares; cash -= cost
     9. print the receipt block exactly as in the target above
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void buyStock(void)
{
    char sym[MAX_SYM];
    struct Holding *h;
    double price, cost;
    int shares, idx;

    showMarketSnapshot();
    printf("  Cash available: PHP %.2f\n", cash);
    readSymbol("\n  Ticker to BUY           : ", sym);
    if (sym[0] == '\0') return;
    shares = readInt("  How many shares (1-9999): ", 1, 9999);
    if (feof(stdin)) return;

    price = lastPrice(findStock(sym));
    cost = price * (double)shares;
    printf("  Order check: %d x %s @ %.2f = %.2f  (cash: %.2f)\n",
           shares, sym, price, cost, cash);
    if (cost > cash) {
        printf("  [X] REJECTED - not enough cash. Need %.2f, you have %.2f.\n",
               cost, cash);
        return;
    }

    idx = findHolding(sym);
    if (idx < 0) {
        if (holdingCount >= MAX_HOLDINGS) {
            printf("  [X] REJECTED - portfolio full (%d tickers max).\n", MAX_HOLDINGS);
            return;
        }
        idx = holdingCount++;
        myStrCopy(holdings[idx].symbol, sym);
        holdings[idx].shares = 0;
        holdings[idx].avgCost = 0.0;
    }

    h = &holdings[idx];
    h->avgCost = (h->avgCost * h->shares + cost) / (h->shares + shares);
    h->shares += shares;
    cash -= cost;

    printf("  ------------------------------------------------\n");
    printf("   PURCHASE COMPLETE\n");
    printf("   Bought   : %d x %s @ %.2f = %.2f\n", shares, sym, price, cost);
    printf("   Position : %d shares, avg cost %.2f\n", h->shares, h->avgCost);
    printf("   Cash left: %.2f\n", cash);
    printf("  ------------------------------------------------\n");
}

/* FUNCTION: sellStock
   PURPOSE : menu option 7. Sell shares; profit/loss is measured
             against average cost. Selling ALL shares closes the
             position and removes it (array shifted left).
             Crash guards: empty portfolio -> friendly message;
             share count is read with max = shares OWNED, so
             overselling is impossible.
   RECEIVES: nothing (all input read interactively)
   RETURNS : nothing (updates globals: cash, holdings, holdingCount)
   OUTPUT (exact target):
       Your current positions:
        - NVDA      5 shares, avg cost    138.95
       Cash available: 9305.25

       Ticker to SELL: NVDA
       You own 5 share(s) of NVDA.
       How many to sell: 5
       ------------------------------------------------
        SALE COMPLETE
        Sold     : 5 x NVDA @ 138.95 = 694.75
        Result   : +0.00 vs your avg cost 138.95
        Position closed and removed from your portfolio.
        Cash now : 10000.00
       ------------------------------------------------
     guard lines:
       [i] Your portfolio is empty - nothing to sell.
       [X] You do not own AAPL.
   STEPS   :
     1. if holdingCount == 0 -> print the [i] empty line, return
     2. showPortfolioList(); readSymbol("  Ticker to SELL: ", sym)
     3. idx = findHolding(sym); if idx < 0 -> print "  [X] You do not own %s.\n", return
     4. h = &holdings[idx]; print "  You own %d share(s) of %s.\n"
     5. shares = readInt("  How many to sell: ", 1, h->shares)   <- dynamic max!
     6. price = lastPrice(findStock(sym)); proceeds = price * shares
        pl = (price - h->avgCost) * shares
     7. cash += proceeds; h->shares -= shares
     8. print SALE COMPLETE block: sold line, result line
     9. if h->shares == 0: for i = idx .. holdingCount-2:
        holdings[i] = holdings[i+1]   (shift left);
        holdingCount--; print "Position closed and removed from your portfolio."
        else print "   Remaining: %d shares of %s.\n"
     10. print "   Cash now : %.2f\n" and the closing dashes line
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void sellStock(void)
{
    char sym[MAX_SYM];
    struct Holding *h;
    double price, proceeds, pl;
    int shares, idx, i;

    if (holdingCount == 0) {
        printf("  [i] Your portfolio is empty - nothing to sell.\n");
        return;
    }
    showPortfolioList();
    readSymbol("  Ticker to SELL: ", sym);
    if (sym[0] == '\0') return;
    idx = findHolding(sym);
    if (idx < 0) {
        printf("  [X] You do not own %s.\n", sym);
        return;
    }

    h = &holdings[idx];
    printf("  You own %d share(s) of %s.\n", h->shares, sym);
    shares = readInt("  How many to sell: ", 1, h->shares);
    if (feof(stdin)) return;

    price = lastPrice(findStock(sym));
    proceeds = price * shares;
    pl = (price - h->avgCost) * shares;
    if (dabs(pl) < 0.005) pl = 0.0;
    cash += proceeds;
    h->shares -= shares;

    printf("  ------------------------------------------------\n");
    printf("   SALE COMPLETE\n");
    printf("   Sold     : %d x %s @ %.2f = %.2f\n", shares, sym, price, proceeds);
    printf("   Result   : %+.2f vs your avg cost %.2f\n", pl, h->avgCost);
    if (h->shares == 0) {
        for (i = idx; i < holdingCount - 1; i++) holdings[i] = holdings[i + 1];
        holdingCount--;
        printf("   Position closed and removed from your portfolio.\n");
    } else {
        printf("   Remaining: %d shares of %s.\n", h->shares, sym);
    }
    printf("   Cash now : %.2f\n", cash);
    printf("  ------------------------------------------------\n");
}

/* ==================================================================
   SECTION 8: FILE OUTPUT (menu option 9)
   ================================================================== */

/* FUNCTION: exportReport
   PURPOSE : menu option 9. Write a plain-text session report to
             "portfolio_report.txt" in the program's folder - the
             "interact with external data" objective.
   RECEIVES: nothing
   RETURNS : nothing
   OUTPUT (screen): "  [OK] Report saved to portfolio_report.txt (same
             folder as the program)."   - or the error line below.
   OUTPUT (file, target shape):
       ==============================================
        Calagistics - SESSION REPORT (simulated data)
       ==============================================

       MARKET SNAPSHOT (Day 30)
         AAPL   Apple              235.40  30D   +2.85%
         (one line per stock)

       PORTFOLIO (cash on hand: 8610.49)
         NVDA       10 sh @    138.95 avg -> value    1389.51
         (one line per position)

         Invested : 1389.51
         Equity   : 10000.00  (cash + shares)
         Start    : 10000.00
         Session  : +0.00
   STEPS   :
     1. fp = fopen("portfolio_report.txt", "w")
     2. if fp == NULL -> print "  [X] Could not create portfolio_report.txt.\n"
        and return          (ALWAYS check fopen - crash-proof rule)
     3. fprintf the title block, then one line per stock:
        "  %-6s %-14s %10.2f  30D %+7.2f%%\n"
     4. fprintf cash line; one line per holding:
        "  %-6s %6d sh @ %9.2f avg -> value %10.2f\n"
        (accumulate invested while looping)
     5. fprintf invested / equity / start / session lines
     6. fclose(fp); print the [OK] screen message
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void exportReport(void)
{
    FILE *fp = fopen("portfolio_report.txt", "w");
    double invested = 0.0, session;
    int i;

    if (fp == NULL) {
        printf("  [X] Could not create portfolio_report.txt.\n");
        return;
    }
    fprintf(fp, "==============================================\n");
    fprintf(fp, " Calagistics - SESSION REPORT (simulated data)\n");
    fprintf(fp, "==============================================\n\n");
    fprintf(fp, "MARKET SNAPSHOT (Day %d, prices in PHP)\n",
            firstDay + NUM_DAYS - 1);
    for (i = 0; i < NUM_STOCKS; i++)
        fprintf(fp, "  %-6s %-14s %10.2f  30D %+7.2f%%\n", stocks[i].symbol,
                stocks[i].name, lastPrice(&stocks[i]),
                pctChange(&stocks[i], NUM_DAYS - 1));

    fprintf(fp, "\nPORTFOLIO (cash on hand: %.2f)\n", cash);
    for (i = 0; i < holdingCount; i++) {
        double value = lastPrice(findStock(holdings[i].symbol)) * holdings[i].shares;
        invested += value;
        fprintf(fp, "  %-6s %6d sh @ %9.2f avg -> value %10.2f\n",
                holdings[i].symbol, holdings[i].shares, holdings[i].avgCost, value);
    }
    session = cash + invested - START_CASH;
    if (dabs(session) < 0.005) session = 0.0;
    fprintf(fp, "\n  Invested : %.2f\n", invested);
    fprintf(fp, "  Equity   : %.2f  (cash + shares)\n", cash + invested);
    fprintf(fp, "  Start    : %.2f\n", START_CASH);
    fprintf(fp, "  Session  : %+.2f\n", session);
    fclose(fp);
    printf("  [OK] Report saved to portfolio_report.txt (same folder as the program).\n");
}

/* ==================================================================
   SECTION 9: MENU + MAIN PROGRAM LOOP
   ================================================================== */

/* FUNCTION: printMenu
   PURPOSE : draw the main menu box. Called once per loop cycle.
   RECEIVES: nothing
   RETURNS : nothing
   OUTPUT (exact target - copy these lines):
     +=============================================+
     |                MAIN  MENU                   |
     +=============================================+
     |  1. Market snapshot                         |
     |  2. Price history + chart                   |
     |  3. 30-day statistics                       |
     |  4. Trend signal (moving averages)          |
     |  5. Top movers (gainers / losers)           |
     |  6. Buy shares                              |
     |  7. Sell shares                             |
     |  8. My portfolio                            |
     |  9. Save report to file                     |
     |  0. Exit                                    |
     +---------------------------------------------+
   STEPS   :
     1. eleven printf calls - one per line shown above
        (keep the box widths identical or it will look broken)
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void printMenu(void)
{
    printf("\n");
    printf("  +=============================================+\n");
    printf("  |                MAIN  MENU                   |\n");
    printf("  +=============================================+\n");
    printf("  |  1. Market snapshot                         |\n");
    printf("  |  2. Price history + chart                   |\n");
    printf("  |  3. 30-day statistics                       |\n");
    printf("  |  4. Trend signal (moving averages)          |\n");
    printf("  |  5. Top movers (gainers / losers)           |\n");
    printf("  |  6. Buy shares                              |\n");
    printf("  |  7. Sell shares                             |\n");
    printf("  |  8. My portfolio                            |\n");
    printf("  |  9. Save report to file                     |\n");
    printf("  |  10. Next trading day                       |\n");
    printf("  |  0. Exit                                    |\n");
    printf("  +---------------------------------------------+\n");
}

/* FUNCTION: printBanner
   PURPOSE : the title screen printed once at startup.
   RECEIVES: nothing
   RETURNS : nothing
   OUTPUT (exact target):
     =================================================
                 M A R K E T   M O V E S
        Stock Market Analyzer & Portfolio Simulator
             CMSC 18 Final Project - example build
     -------------------------------------------------
       All prices are SIMULATED (fixed random seed),
       so every run shows the same 30 trading days.
       Starting cash: $10,000.00   Companies: 8
       Built with <stdio.h> ONLY - no other libraries.
     =================================================
   STEPS   :
     1. nine printf calls - one per line shown above
     2. optionally change the third line to your real group number
   MEMBER  : ______________
   ------------------------------------------------------------------ */
void printBanner(void)
{
    printf("  =================================================\n");
    printf("              C A L A G I S T I C S\n");
    printf("     Stock Market Analyzer & Portfolio Simulator\n");
    printf("             CMSC 18 Final Project\n");
    printf("  -------------------------------------------------\n");
    printf("    All prices are SIMULATED (fixed random seed),\n");
    printf("    so every run shows the same 30 trading days.\n");
    printf("    Starting cash: PHP 10,000.00   Companies: 8\n");
    printf("    Built with <stdio.h> ONLY - no other libraries.\n");
    printf("  =================================================\n");
}

/* ALREADY PROVIDED - the backbone. Study the do-while + switch:
   - do-while means the program ALWAYS comes back to the menu,
     even after bad input (never-crash restriction), and only
     choice 0 ends it (exit-only-via-menu restriction).
   - switch = the main SELECTION structure of the program.        */
int main(void)
{
    int choice;

    initMarket();
    printBanner();

    do {
        printMenu();
        choice = readInt("  Select option: ", 0, 10);
        switch (choice) {
            case 1: showMarketSnapshot(); break;
            case 2: showHistory();        break;
            case 3: showStats();          break;
            case 4: showSignal();         break;
            case 5: showMovers();         break;
            case 6: buyStock();           break;
            case 7: sellStock();          break;
            case 8: showPortfolio();      break;
            case 9: exportReport();       break;
            case 10: nextTradingDay();    break;
            case 0:
                printf("\n  Thanks for using Calagistics. Goodbye!\n");
                printf("  (All data was simulated - not real prices.)\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

/* ==================================================================
   REQUIREMENT MAP - tick these off as the build order advances
   ------------------------------------------------------------------
   [ ] Selection       main switch, verdict ladders, trade checks
   [ ] Repetition      main do-while, random walk, averages, bubble sort
   [ ] Array           Stock.prices[30], stocks[], holdings[], order[]
   [ ] String          symbol/name buffers + myStrCmp/myStrCopy/toUpperCase
   [ ] Pointer         findStock/pickStock return struct Stock *,
                       swapInt(int*,int*), pointer-walking string helpers
   [ ] User functions  30+ functions besides main()
   [ ] Structure       struct Stock, struct Holding, struct StockSeed
   [ ] stdio.h only    own LCG, own strings, dabs(), fixed seed
   [ ] Never crashes   readInt/readSymbol re-ask, fopen NULL check,
                       price floor 1.00, span floor 0.01, oversell
                       impossible, capacity check, empty checks
   ================================================================== */