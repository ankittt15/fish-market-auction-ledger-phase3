#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <cstdio>
using namespace std;

const string FILE_NAME = "auctions.dat";

// INPUT FUNCTIONS

int readInt(string msg)
{
    string s;
    int n;

    while (true)
    {
        cout << msg;
        getline(cin, s);
        stringstream ss(s);

        if (ss >> n)
        {
            ss >> ws;
            if (ss.eof()) return n;
        }
        cout << "Invalid integer!\n";
    }
}

double readDouble(string msg)
{
    string s;
    double n;

    while (true)
    {
        cout << msg;
        getline(cin, s);
        stringstream ss(s);

        if (ss >> n)
        {
            ss >> ws;
            if (ss.eof() && isfinite(n) && n > 0)
                return n;
        }
        cout << "Enter a positive number!\n";
    }
}

string readText(string msg)
{
    string s;
    do
    {
        cout << msg;
        getline(cin, s);
        if (s.find_first_not_of(" \t") != string::npos)
            return s;
        cout << "Field cannot be empty!\n";
    } while (true);
}

string readContact(string msg)
{
    string s;

    while (true)
    {
        cout << msg;
        getline(cin, s);

        bool valid = s.length() == 10;

        for (char c : s)
            if (c < '0' || c > '9') valid = false;

        if (valid) return s;
        cout << "Enter valid 10-digit contact!\n";
    }
}

// BASE CLASS

class Participant
{
protected:
    int id;
    string name, contact;

public:
    Participant() : id(0) {}

    Participant(int i, string n, string c)
        : id(i), name(n), contact(c) {}

    Participant(const Participant& p)
        : id(p.id), name(p.name), contact(p.contact) {}

    virtual void input() = 0;
    virtual void display(ostream& out) const = 0;

    virtual ~Participant() {}
};

// SELLER CLASS

class Seller : public Participant
{
public:
    Seller() : Participant() {}

    Seller(int i, string n, string c)
        : Participant(i, n, c) {}

    Seller(const Seller& s) : Participant(s) {}

    void input() override
    {
        id = readInt("Seller ID: ");
        while (id <= 0) id = readInt("Enter positive ID: ");

        name = readText("Seller Name: ");
        contact = readContact("Seller Contact: ");
    }

    void display(ostream& out) const override
    {
        out << "\nSeller ID: " << id
            << "\nSeller Name: " << name
            << "\nSeller Contact: " << contact;
    }

    int getID() const { return id; }
    string getName() const { return name; }
    string getContact() const { return contact; }
};

// BUYER CLASS

class Buyer : public Participant
{
    string buyerType;

public:
    Buyer() : Participant() {}

    Buyer(int i, string n, string c, string t)
        : Participant(i, n, c), buyerType(t) {}

    Buyer(const Buyer& b)
        : Participant(b), buyerType(b.buyerType) {}

    void input() override
    {
        id = readInt("Buyer ID: ");
        while (id <= 0) id = readInt("Enter positive ID: ");

        name = readText("Buyer Name: ");
        contact = readContact("Buyer Contact: ");

        do
        {
            buyerType = readText("Buyer Type (Wholesale/Retail): ");
        }
        while (buyerType != "Wholesale" &&
               buyerType != "wholesale" &&
               buyerType != "Retail" &&
               buyerType != "retail");
    }

    void display(ostream& out) const override
    {
        out << "\nBuyer ID: " << id
            << "\nBuyer Name: " << name
            << "\nBuyer Contact: " << contact
            << "\nBuyer Type: " << buyerType;
    }

    int getID() const { return id; }
    string getName() const { return name; }
    string getContact() const { return contact; }
    string getType() const { return buyerType; }
};

// FIXED-SIZE BINARY RECORD

struct DiskRecord
{
    int auctionID;
    int sellerID;
    char sellerName[50], sellerContact[11];
    int buyerID;
    char buyerName[50], buyerContact[11], buyerType[20];
    char fishName[50];
    double quantity, startingPrice, highestBid, finalAmount;
};

void copyText(char dest[], string src, int size)
{
    int i = 0;
    while (i < size - 1 && i < src.length())
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// AUCTION CLASS

class Auction
{
    int auctionID;
    Seller seller;
    Buyer buyer;
    string fishName;
    double quantity, startingPrice, highestBid, finalAmount;

    static int totalAuctions, nextID;

public:

    Auction() : auctionID(0), quantity(0),
                startingPrice(0), highestBid(0), finalAmount(0) {}

    Auction(int id, Seller s, Buyer b, string fish,
            double q, double start, double bid)
        : auctionID(id), seller(s), buyer(b), fishName(fish),
          quantity(q), startingPrice(start), highestBid(bid)
    {
        calculateAmount();
    }

    Auction(const Auction& a)
        : auctionID(a.auctionID), seller(a.seller), buyer(a.buyer),
          fishName(a.fishName), quantity(a.quantity),
          startingPrice(a.startingPrice), highestBid(a.highestBid),
          finalAmount(a.finalAmount) {}

    ~Auction() {}

    static int generateID() { return nextID++; }
    static int getTotalAuctions() { return totalAuctions; }
    static void setTotal(int n) { totalAuctions = n; }
    static void setNextID(int n) { nextID = n; }

    void calculateAmount()
    {
        finalAmount = quantity * highestBid;
    }

    int getID() const { return auctionID; }

    // DYNAMIC MEMORY + VIRTUAL FUNCTIONS

    void createAuction()
    {
        Participant* p = new Seller;
        p->input();
        seller = *static_cast<Seller*>(p);
        delete p;

        p = new Buyer;
        p->input();
        buyer = *static_cast<Buyer*>(p);
        delete p;

        fishName = readText("Fish Name: ");
        quantity = readDouble("Quantity (kg): ");
        startingPrice = readDouble("Starting Price per kg: ");
        highestBid = readDouble("Highest Bid per kg: ");

        while (highestBid < startingPrice)
            highestBid = readDouble("Bid must be >= starting price: ");

        auctionID = generateID();
        calculateAmount();
        totalAuctions++;

        cout << "\nAuction created! ID: " << auctionID
             << "\nFinal Amount: Rs. " << finalAmount << "\n";
    }

    void display(ostream& out) const
    {
        out << "\n========== AUCTION DETAILS =========="
            << "\nAuction ID: " << auctionID;

        const Participant* p = &seller;
        p->display(out);

        p = &buyer;
        p->display(out);

        out << "\nFish Name: " << fishName
            << "\nQuantity: " << quantity << " kg"
            << "\nStarting Price: Rs. " << startingPrice
            << "\nHighest Bid: Rs. " << highestBid
            << "\nFinal Amount: Rs. " << fixed
            << setprecision(2) << finalAmount
            << "\n====================================\n";
    }

    // TYPE CONVERSION: AUCTION TO DOUBLE

    operator double() const { return finalAmount; }

    // BINARY CONVERSION

    DiskRecord toRecord() const
    {
        DiskRecord r{};

        r.auctionID = auctionID;
        r.sellerID = seller.getID();
        copyText(r.sellerName, seller.getName(), 50);
        copyText(r.sellerContact, seller.getContact(), 11);

        r.buyerID = buyer.getID();
        copyText(r.buyerName, buyer.getName(), 50);
        copyText(r.buyerContact, buyer.getContact(), 11);
        copyText(r.buyerType, buyer.getType(), 20);

        copyText(r.fishName, fishName, 50);

        r.quantity = quantity;
        r.startingPrice = startingPrice;
        r.highestBid = highestBid;
        r.finalAmount = finalAmount;

        return r;
    }

    void fromRecord(const DiskRecord& r)
    {
        auctionID = r.auctionID;

        seller = Seller(r.sellerID, r.sellerName, r.sellerContact);
        buyer = Buyer(r.buyerID, r.buyerName,
                      r.buyerContact, r.buyerType);

        fishName = r.fishName;
        quantity = r.quantity;
        startingPrice = r.startingPrice;
        highestBid = r.highestBid;
        finalAmount = r.finalAmount;
    }

    // OPERATOR OVERLOADING

    friend istream& operator>>(istream& in, Auction& a)
    {
        a.createAuction();
        return in;
    }

    friend ostream& operator<<(ostream& out, const Auction& a)
    {
        a.display(out);
        return out;
    }

    bool operator==(const Auction& a) const
    {
        return auctionID == a.auctionID;
    }

    bool operator<(const Auction& a) const
    {
        return finalAmount < a.finalAmount;
    }

    bool operator!=(const Auction& a) const
    {
        return auctionID != a.auctionID;
    }
};

int Auction::totalAuctions = 0;
int Auction::nextID = 1001;

// SAVE RECORD

bool saveAuction(const Auction& a)
{
    fstream file(FILE_NAME, ios::binary | ios::out | ios::app);
    if (!file) return false;

    DiskRecord r = a.toRecord();
    file.write(reinterpret_cast<char*>(&r), sizeof(r));

    bool ok = file.good();
    file.close();
    return ok;
}

// LOAD RECORDS

int loadAuctions(Auction records[], int max)
{
    fstream file(FILE_NAME, ios::binary | ios::in);

    if (!file)
    {
        Auction::setTotal(0);
        Auction::setNextID(1001);
        return 0;
    }

    DiskRecord r;
    int count = 0, highest = 1000;

    while (file.read(reinterpret_cast<char*>(&r), sizeof(r)))
    {
        if (count >= max) break;

        records[count++].fromRecord(r);
        if (r.auctionID > highest) highest = r.auctionID;
    }

    file.close();
    Auction::setTotal(count);
    Auction::setNextID(highest + 1);

    return count;
}

// SEARCH USING SEEKG()

bool searchAuction(int id)
{
    fstream file(FILE_NAME, ios::binary | ios::in);
    if (!file) return false;

    DiskRecord r;
    streamoff pos = 0;

    while (true)
    {
        file.clear();
        file.seekg(pos, ios::beg);

        if (!file.read(reinterpret_cast<char*>(&r), sizeof(r)))
            break;

        if (r.auctionID == id)
        {
            Auction temp;
            temp.fromRecord(r);
            cout << temp;
            file.close();
            return true;
        }

        pos += sizeof(r);
    }

    file.close();
    cout << "Auction not found!\n";
    return false;
}

// UPDATE USING SEEKP()

void updateAuction(int id)
{
    fstream file(FILE_NAME, ios::binary | ios::in | ios::out);
    if (!file) return;

    DiskRecord r;
    streamoff pos = 0;

    while (true)
    {
        file.clear();
        file.seekg(pos, ios::beg);

        if (!file.read(reinterpret_cast<char*>(&r), sizeof(r)))
            break;

        if (r.auctionID == id)
        {
            cout << "\nCurrent Quantity: " << r.quantity
                 << "\nCurrent Bid: " << r.highestBid;

            char confirm;
            cout << "\nConfirm Update (Y/N): ";
            cin >> confirm;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (confirm != 'Y' && confirm != 'y')
            {
                cout << "Update cancelled!\n";
                file.close();
                return;
            }

            int choice = readInt("1. Update Quantity\n2. Update Bid\nChoice: ");

            if (choice == 1)
                r.quantity = readDouble("New Quantity: ");

            else if (choice == 2)
            {
                r.highestBid = readDouble("New Bid: ");

                while (r.highestBid < r.startingPrice)
                    r.highestBid = readDouble("Bid must be >= starting price: ");
            }
            else
            {
                cout << "Invalid choice!\n";
                file.close();
                return;
            }

            r.finalAmount = r.quantity * r.highestBid;

            file.clear();
            file.seekp(pos, ios::beg);
            file.write(reinterpret_cast<char*>(&r), sizeof(r));

            cout << (file ? "Updated successfully!\n" : "Update failed!\n");
            file.close();
            return;
        }

        pos += sizeof(r);
    }

    cout << "Auction not found!\n";
    file.close();
}

// DELETE RECORD

void deleteAuction(int id)
{
    ifstream in(FILE_NAME, ios::binary);
    if (!in) return;

    DiskRecord r;
    bool found = false;

    while (in.read(reinterpret_cast<char*>(&r), sizeof(r)))
        if (r.auctionID == id) found = true;

    in.close();

    if (!found)
    {
        cout << "Auction not found!\n";
        return;
    }

    char confirm;
    cout << "Confirm Delete (Y/N): ";
    cin >> confirm;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (confirm != 'Y' && confirm != 'y')
    {
        cout << "Deletion cancelled!\n";
        return;
    }

    ifstream source(FILE_NAME, ios::binary);
    ofstream temp("temp.dat", ios::binary);

    if (!source || !temp)
    {
        cout << "File error!\n";
        source.close();
        temp.close();
        remove("temp.dat");
        return;
    }

    while (source.read(reinterpret_cast<char*>(&r), sizeof(r)))
        if (r.auctionID != id)
            temp.write(reinterpret_cast<char*>(&r), sizeof(r));

    bool ok = source.eof() && temp.good();

    source.close();
    temp.close();

    if (!ok)
    {
        remove("temp.dat");
        cout << "Deletion failed!\n";
        return;
    }

    if (remove(FILE_NAME.c_str()) == 0 &&
        rename("temp.dat", FILE_NAME.c_str()) == 0)
        cout << "Auction deleted successfully!\n";
    else
        cout << "File replacement failed! Check your files.\n";
}

// DISPLAY ALL

void displayAll(Auction records[], int count)
{
    if (count == 0)
    {
        cout << "No records available!\n";
        return;
    }

    for (int i = 0; i < count; i++)
        cout << records[i];
}

// SUMMARY

void summary(Auction records[], int count)
{
    if (count == 0)
    {
        cout << "No records available!\n";
        return;
    }

    double quantity = 0, revenue = 0;
    Auction highest = records[0];

    for (int i = 0; i < count; i++)
    {
        quantity += records[i].toRecord().quantity;
        revenue += static_cast<double>(records[i]);

        if (highest < records[i])
            highest = records[i];
    }

    cout << "\n========== AUCTION SUMMARY =========="
         << "\nTotal Auctions: " << count
         << "\nTotal Quantity: " << quantity << " kg"
         << "\nTotal Revenue: Rs. " << fixed << setprecision(2)
         << revenue
         << "\nHighest Auction ID: " << highest.getID()
         << "\nHighest Auction Amount: Rs. "
         << static_cast<double>(highest)
         << "\n====================================\n";
}

// MAIN FUNCTION

int main()
{
    Auction records[100];
    int count = loadAuctions(records, 100), choice;

    cout << "\nFISH MARKET AUCTION LEDGER\n";
    cout << "Loaded Records: " << count << "\n";

    do
    {
        cout << "\n========== MAIN MENU =========="
             << "\n1. Create Auction"
             << "\n2. Display All Auctions"
             << "\n3. Search Auction"
             << "\n4. Update Auction"
             << "\n5. Delete Auction"
             << "\n6. Auction Summary"
             << "\n7. Exit\n";

        choice = readInt("Enter Choice: ");

        switch (choice)
        {
            case 1:
            {
                if (count >= 100)
                {
                    cout << "Storage full!\n";
                    break;
                }

                Auction* ptr = new Auction;
                cin >> *ptr;

                bool duplicate = false;

                for (int i = 0; i < count; i++)
                    if (records[i] == *ptr)
                        duplicate = true;

                if (duplicate)
                {
                    cout << "Duplicate ID!\n";
                    Auction::setTotal(Auction::getTotalAuctions() - 1);
                }
                else if (saveAuction(*ptr))
                {
                    records[count++] = *ptr;
                    cout << "Record saved successfully!\n";
                }
                else
                {
                    cout << "Save failed!\n";
                    Auction::setTotal(Auction::getTotalAuctions() - 1);
                }

                delete ptr;
                break;
            }

            case 2:
                displayAll(records, count);
                break;

            case 3:
                searchAuction(readInt("Enter Auction ID: "));
                break;

            case 4:
                updateAuction(readInt("Enter Auction ID: "));
                count = loadAuctions(records, 100);
                break;

            case 5:
                deleteAuction(readInt("Enter Auction ID: "));
                count = loadAuctions(records, 100);
                break;

            case 6:
                summary(records, count);
                break;

            case 7:
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}
