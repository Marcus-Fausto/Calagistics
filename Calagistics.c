#include <stdio.h>
/* ==================================================================
   Calagistics - Stock Market Analyzer
   CMSC 18 Final Project
   ------------------------------------------------------------------
   This program simulates 30 trading days for 8 companies, then lets the user
   study the market and trade it with virtual PHP 10,000.
   ================================================================== */

#include <stdio.h>

/* ------------------------------------------------------------------
   SECTION 0: CONFIGURATION CONSTANTS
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
   SECTION 1: DATA STRUCTURES
   ------------------------------------------------------------------ */

/* One company. It's identity, its settings, and 30 days of prices. */
struct Stock {
    char   symbol[MAX_SYM];   /* ticker, e.g. "AAPL"                    */
    char   name[MAX_NAME];    /* company name                           */
    double startPrice;        /* price just before day 1                */
    double drift;             /* average daily trend (0.002 = +0.2%/day)*/
    double vol;               /* size of random daily swing (0.02 = 2%) */
    double prices[NUM_DAYS];  /* closing price of each day */
};

/* One position the user owns. */
struct Holding {
    char   symbol[MAX_SYM];   /* which stock the user owns              */
    int    shares;            /* how many shares                        */
    double avgCost;           /* average purchase price per share       */
};

/* The fixed factory settings of one company, kept apart
   from the 30 generated prices. */
struct StockSeed {
    char   symbol[MAX_SYM];
    char   name[MAX_NAME];
    double startPrice;
    double drift;
    double vol;
};

/* The program's whole database in plain global arrays. */
struct Stock   stocks[NUM_STOCKS];
struct Holding holdings[MAX_HOLDINGS];
int            holdingCount = 0;      /* how many positions are open */
double         cash         = START_CASH;
int            firstDay     = 1;      /* day number of prices[0]     */

/* Fixed seed*/
unsigned long rngState = 20261127UL;

/* Function prototypes */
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

/* ------------------------------------------------------------------
   SECTION 2: LIBRARY FUNCTIONS
   ------------------------------------------------------------------ */

/* dabs: absolute value of a double */
double dabs(double x)
{
    if (x < 0.0) return -x;
    return x;
}

/* myStrLen: counts the characters before the '\0' */
int myStrLen(const char *s)
{
    int count = 0;
    while (s[count] != '\0') count++;
    return count;
}

/* myStrCmp: compares two strings, returns 0 when they are equal */
int myStrCmp(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) { a++; b++; }
    return (int)((unsigned char)*a - (unsigned char)*b);
}

/* myStrCopy: copies one string into another */
void myStrCopy(char *dest, const char *src)
{
    while ((*dest = *src) != '\0') { dest++; src++; }
}

/* toUpperCase: turns a string into CAPITALS in place. */
void toUpperCase(char *s)
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'a' && s[i] <= 'z') s[i] -= 32;
}

/* nextRandom: our own pseudo-random number generator */
int nextRandom(int limit)
{
    rngState = (rngState * 1103515245UL + 12345UL) % 2147483648UL;
    return (int)((rngState / 65536UL) % (unsigned long)limit);
}

/* ------------------------------------------------------------------
   SECTION 3: SAFE INPUT HELPERS
   ------------------------------------------------------------------ */

/* clearInputBuffer */
void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* readInt: asks until the user types a whole number inside [min, max], then
   returns it. */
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

/* readSymbol: asks for a ticker until it exists in the market. Used by Buy and Sell. */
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

/* ------------------------------------------------------------------
   SECTION 4: MARKET DATA - SIMULATION
   The source of every number in the program.
   ------------------------------------------------------------------ */

/* lastPrice: the most recent closing price */
double lastPrice(const struct Stock *s)
{
    return s->prices[NUM_DAYS - 1];
}

/* pctChange: percent change between 'days' days ago and today. */
double pctChange(const struct Stock *s, int days)
{
    double old = s->prices[NUM_DAYS - 1 - days];
    return (lastPrice(s) - old) / old * 100.0;
}

/* sma: the simple moving average of the last 'window' closing prices. */
double sma(const struct Stock *s, int window)
{
    double sum = 0.0;
    int d;
    for (d = NUM_DAYS - window; d < NUM_DAYS; d++) sum += s->prices[d];
    return sum / (double)window;
}

/* generateHistory: fills ONE stock's 30 prices with a random walk */
void generateHistory(struct Stock *s)
{
    double price = s->startPrice;
    int d;

    for (d = 0; d < NUM_DAYS; d++) {
        price = nextPrice(s, price);
        s->prices[d] = price;
    }
}

/* nextPrice: one step of the random walk. Used for the initial history and
   for the next trading day. Never goes below 1.00. */
double nextPrice(const struct Stock *s, double price)
{
    double shock = ((double)nextRandom(2001) - 1000.0) / 1000.0;

    price = price * (1.0 + s->drift + shock * s->vol);
    if (price < 1.0) price = 1.0;
    return price;
}

/* nextTradingDay (menu 10): drops each stock's oldest price, shifts the rest
   one place left and adds a fresh closing price. */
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

/* initMarket: creates the 8 companies from the catalog below and simulates
   each one's 30-day price history. Runs ONCE at startup. */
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

/* ------------------------------------------------------------------
   SECTION 5: SEARCH HELPERS
   Two "where is it?" lookups: one in the market, one in the portfolio.
   ------------------------------------------------------------------ */

/* findStock: looks up a ticker in the market and returns the ADDRESS of the
   matching stock, or NULL when it does not exist (readSymbol checks this). */
struct Stock *findStock(const char *sym)
{
    int i;
    for (i = 0; i < NUM_STOCKS; i++)
        if (myStrCmp(stocks[i].symbol, sym) == 0) return &stocks[i];
    return NULL;
}

/* findHolding: looks up a ticker in the user's portfolio; returns the array
   index when owned, -1 when not. */
int findHolding(const char *sym)
{
    int i;
    for (i = 0; i < holdingCount; i++)
        if (myStrCmp(holdings[i].symbol, sym) == 0) return i;
    return -1;
}

/* ------------------------------------------------------------------
   SECTION 6: VIEW / ANALYSIS FEATURES (menu options 1-5)
   Every screen that reads the prices and prints a conclusion.
   ------------------------------------------------------------------ */

/* printTitle: reusable section header used by every screen. */
void printTitle(const char *title)
{
    printf("\n--------------- %s ---------------\n", title);
}

/* showMarketSnapshot (menu 1): one line per stock. Last price, 1-day and
   30-day change. Also printed before buying so prices are visible. */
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

/* pickStock: lets the user choose a stock by NUMBER instead of typing a
   ticker. Returns a pointer so the big struct is never copied around.
   Shared by options 2, 3 and 4. */
struct Stock *pickStock(void)
{
    int i, pick;

    printf("\n  %-6s %-16s %8s\n", "No.", "Company", "Ticker");
    for (i = 0; i < NUM_STOCKS; i++)
        printf("  %-6d %-16s %8s\n", i + 1, stocks[i].name, stocks[i].symbol);
    pick = readInt("  Choose a stock (number): ", 1, NUM_STOCKS);
    return &stocks[pick - 1];
}

/* drawChart: the ASCII chart - one bar per day for the last 15 days; a
   longer bar means the price sat higher between that window's low and high. */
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

/* showHistory (menu 2): prints one stock's 30 closing prices (3 per row),
   then its chart. */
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

/* showStats (menu 3): average, highest, lowest, volatility and trend for one
   stock, ending in a plain-language verdict like "Steady uptrend". */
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

/* showSignal (menu 4): compares the 7-day average (fast line) with the
   15-day average (slow line) and prints a BULLISH / BEARISH / NEUTRAL
   signal, plus how the latest price sits against the fast line. */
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

/* swapInt: swaps two ints through pointers. */
void swapInt(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

/* showMovers (menu 5): bubble-sorts an INDEX array by 30-day change (the
   stocks themselves keep their original order) and prints the top 3 gainers
   and top 3 losers. */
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

/* ------------------------------------------------------------------
   SECTION 7: TRADING FEATURES (menu options 6-8)
   The only functions that touch cash and holdings.
   ------------------------------------------------------------------ */

/* showPortfolioList: small helper for the Buy/Sell screens. Lists the open
   positions and the cash so the user can decide. */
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

/* showPortfolio (menu 8): The full portfolio table, value and profit/loss
   per position, plus invested total, equity and session P/L. */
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

/* buyStock (menu 6): buys shares with full validation, in a deliberate
   order: ticker exists, shares valid, enough cash, room in portfolio. */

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
    /* average cost of the shares you already had together with the new ones */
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

/* sellStock (menu 7): sells shares; profit/loss is measured against the
   average cost. Selling all shares closes and removes the
   position. */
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
        /* shift the rest of the list one slot left to close the gap */
        for (i = idx; i < holdingCount - 1; i++) holdings[i] = holdings[i + 1];
        holdingCount--;
        printf("   Position closed and removed from your portfolio.\n");
    } else {
        printf("   Remaining: %d shares of %s.\n", h->shares, sym);
    }
    printf("   Cash now : %.2f\n", cash);
    printf("  ------------------------------------------------\n");
}

/* ------------------------------------------------------------------
   SECTION 8: FILE OUTPUT (menu option 9)
   ------------------------------------------------------------------ */

/* exportReport (menu 9): writes a plain-text session report to
   portfolio_report.txt in the program's folder. fopen is always checked
   for NULL before use. */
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

/* ------------------------------------------------------------------
   SECTION 9: MENU + MAIN PROGRAM LOOP
   ------------------------------------------------------------------ */

/* printMenu: draws the main menu box. */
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

/* printBanner: the title screen, printed once at startup. */
void printBanner(void)
{
    printf("  =================================================\n");
    printf("              C A L A G I S T I C S\n");
    printf("              Stock Market Analyzer\n");
    printf("              CMSC 18 Final Project\n");
    printf("  -------------------------------------------------\n");
    printf("    All prices are simulated with a fixed random seed,\n");
    printf("    so every run shows the same 30 trading days.\n");
    printf("    Starting cash: PHP 10,000.00   Companies: 8\n");
    printf("  =================================================\n");
}

/* main: the backbone. initMarket, banner, then a do-while menu loop. The switch is the main selection structure. */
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
                break;
        }
    } while (choice != 0);

    return 0;
}