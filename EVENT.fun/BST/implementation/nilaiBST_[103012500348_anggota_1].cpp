#include "../header/TIKET_BST.h"

bool isSmaller(infotype_tiket left, infotype_tiket right)
{
    if (left.jumlahTiket < right.jumlahTiket)
    {
        return true;
    }
    else if (left.jumlahTiket == right.jumlahTiket)
    {
        return left.namaPembeli < right.namaPembeli;
    }
    return false;
}

void hitungTotalHarga(infotype_tiket &x, int hargaSatuan)
{
    x.totalHarga = x.jumlahTiket * hargaSatuan;
}

bool isEmptyBST(BST T)
{
    return (T.root == nullptr);
}

void createBST(BST &T)
{
    T.root = nullptr;
}

adrTiket alokasiTiket(infotype_tiket x)
{
    adrTiket P = new nodeTiket;
    P->info = x;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void dealokasiTiket(adrTiket &P)
{
    if (P != nullptr)
    {
        P->left = nullptr;
        P->right = nullptr;
        delete P;
        P = nullptr;
    }
}

adrTiket searchTiket(BST T, int jumlahTiket, string namaPembeli)
{
    adrTiket curr = T.root;
    while (curr != nullptr)
    {
        if (curr->info.jumlahTiket == jumlahTiket && curr->info.namaPembeli == namaPembeli)
        {
            return curr;
        }

        if (jumlahTiket < curr->info.jumlahTiket ||
           (jumlahTiket == curr->info.jumlahTiket && namaPembeli < curr->info.namaPembeli))
        {
            curr = curr->left;
        }
        else
        {
            curr = curr->right;
        }
    }
    return nullptr;
}

void insertBST(BST &T, adrTiket P)
{
    if (P == nullptr)
    {
        return;
    }

    if (isEmptyBST(T))
    {
        T.root = P;
        return;
    }

    adrTiket parent = nullptr;
    adrTiket curr = T.root;
    while (curr != nullptr)
    {
        parent = curr;
        if (isSmaller(P->info, curr->info))
        {
            curr = curr->left;
        }
        else
        {
            curr = curr->right;
        }
    }

    if (isSmaller(P->info, parent->info))
    {
        parent->left = P;
    }
    else
    {
        parent->right = P;
    }
}

void deleteNodeByAddress(BST &T, adrTiket &P)
{
    if (isEmptyBST(T) || P == nullptr)
    {
        return;
    }

    adrTiket parent = nullptr;
    adrTiket curr = T.root;

    while (curr != nullptr && curr != P)
    {
        parent = curr;
        if (isSmaller(P->info, curr->info))
        {
            curr = curr->left;
        }
        else
        {
            curr = curr->right;
        }
    }

    if (curr == nullptr)
    {
        return;
    }

    // Jika punya 2 anak, ganti dengan penerus inorder (terkecil di subtree kanan)
    if (curr->left != nullptr && curr->right != nullptr)
    {
        adrTiket succParent = curr;
        adrTiket succ = curr->right;
        while (succ->left != nullptr)
        {
            succParent = succ;
            succ = succ->left;
        }
        curr->info = succ->info;
        parent = succParent;
        curr = succ;
    }

    adrTiket child = (curr->left != nullptr) ? curr->left : curr->right;

    if (parent == nullptr)
    {
        T.root = child;
    }
    else if (parent->left == curr)
    {
        parent->left = child;
    }
    else
    {
        parent->right = child;
    }

    dealokasiTiket(curr);
    P = nullptr;
}

void deleteTiketByKey(BST &T, int jumlahTiket, string namaPembeli)
{
    if (isEmptyBST(T))
    {
        return;
    }

    adrTiket parent = nullptr;
    adrTiket curr = T.root;

    while (curr != nullptr && !(curr->info.jumlahTiket == jumlahTiket && curr->info.namaPembeli == namaPembeli))
    {
        parent = curr;
        if (jumlahTiket < curr->info.jumlahTiket ||
           (jumlahTiket == curr->info.jumlahTiket && namaPembeli < curr->info.namaPembeli))
        {
            curr = curr->left;
        }
        else
        {
            curr = curr->right;
        }
    }

    if (curr == nullptr)
    {
        return;
    }

    // Jika punya 2 anak, ganti dengan penerus inorder (terkecil di subtree kanan)
    if (curr->left != nullptr && curr->right != nullptr)
    {
        adrTiket succParent = curr;
        adrTiket succ = curr->right;
        while (succ->left != nullptr)
        {
            succParent = succ;
            succ = succ->left;
        }
        curr->info = succ->info;
        parent = succParent;
        curr = succ;
    }

    adrTiket child = (curr->left != nullptr) ? curr->left : curr->right;

    if (parent == nullptr)
    {
        T.root = child;
    }
    else if (parent->left == curr)
    {
        parent->left = child;
    }
    else
    {
        parent->right = child;
    }

    dealokasiTiket(curr);
}

void printInOrder(BST T)
{
    if (isEmptyBST(T))
    {
        cout << "  (BST Kosong)" << endl;
        return;
    }

    adrTiket stackNode[1000];
    int top = -1;
    adrTiket curr = T.root;

    while (curr != nullptr || top >= 0)
    {
        while (curr != nullptr)
        {
            if (top < 999)
            {
                stackNode[++top] = curr;
            }
            curr = curr->left;
        }

        curr = stackNode[top--];
        cout << "  - " << curr->info.namaPembeli
             << " | Konser: " << curr->info.idKonser
             << " | Jumlah: " << curr->info.jumlahTiket
             << " | Total: Rp" << curr->info.totalHarga
             << " | Status: " << curr->info.statusPembayaran << endl;
        curr = curr->right;
    }
}

void printPreOrder(BST T)
{
    if (isEmptyBST(T))
    {
        cout << "  (BST Kosong)" << endl;
        return;
    }

    adrTiket stackNode[1000];
    int top = -1;
    stackNode[++top] = T.root;

    while (top >= 0)
    {
        adrTiket curr = stackNode[top--];
        cout << "  - " << curr->info.namaPembeli
             << " | Konser: " << curr->info.idKonser
             << " | Jumlah: " << curr->info.jumlahTiket
             << " | Total: Rp" << curr->info.totalHarga
             << " | Status: " << curr->info.statusPembayaran << endl;

        if (curr->right != nullptr && top < 999)
        {
            stackNode[++top] = curr->right;
        }
        if (curr->left != nullptr && top < 999)
        {
            stackNode[++top] = curr->left;
        }
    }
}

void printPostOrder(BST T)
{
    if (isEmptyBST(T))
    {
        cout << "  (BST Kosong)" << endl;
        return;
    }

    adrTiket stackNode[1000];
    int top = -1;
    adrTiket curr = T.root;
    adrTiket lastVisited = nullptr;

    while (curr != nullptr || top >= 0)
    {
        if (curr != nullptr)
        {
            if (top < 999)
            {
                stackNode[++top] = curr;
            }
            curr = curr->left;
        }
        else
        {
            adrTiket peekNode = stackNode[top];
            if (peekNode->right != nullptr && lastVisited != peekNode->right)
            {
                curr = peekNode->right;
            }
            else
            {
                cout << "  - " << peekNode->info.namaPembeli
                     << " | Konser: " << peekNode->info.idKonser
                     << " | Jumlah: " << peekNode->info.jumlahTiket
                     << " | Total: Rp" << peekNode->info.totalHarga
                     << " | Status: " << peekNode->info.statusPembayaran << endl;
                lastVisited = stackNode[top--];
            }
        }
    }
}

adrTiket findMin(BST T)
{
    if (isEmptyBST(T))
    {
        return nullptr;
    }

    adrTiket curr = T.root;
    while (curr->left != nullptr)
    {
        curr = curr->left;
    }
    return curr;
}

adrTiket findMax(BST T)
{
    if (isEmptyBST(T))
    {
        return nullptr;
    }

    adrTiket curr = T.root;
    while (curr->right != nullptr)
    {
        curr = curr->right;
    }
    return curr;
}

int hitungTinggi(BST T)
{
    if (isEmptyBST(T))
    {
        return 0;
    }

    adrTiket q[1000];
    int front = 0, rear = 0;
    q[rear++] = T.root;
    int tinggi = 0;

    while (front < rear)
    {
        int levelSize = rear - front;
        tinggi++;
        for (int i = 0; i < levelSize; i++)
        {
            adrTiket curr = q[front++];
            if (curr->left != nullptr && rear < 1000)
            {
                q[rear++] = curr->left;
            }
            if (curr->right != nullptr && rear < 1000)
            {
                q[rear++] = curr->right;
            }
        }
    }
    return tinggi;
}

int hitungJumlahNode(BST T)
{
    if (isEmptyBST(T))
    {
        return 0;
    }

    adrTiket stackNode[1000];
    int top = -1;
    stackNode[++top] = T.root;
    int count = 0;

    while (top >= 0)
    {
        adrTiket curr = stackNode[top--];
        count++;

        if (curr->right != nullptr && top < 999)
        {
            stackNode[++top] = curr->right;
        }
        if (curr->left != nullptr && top < 999)
        {
            stackNode[++top] = curr->left;
        }
    }
    return count;
}

void createDataTiket(infotype_tiket &x)
{
    cout << "Masukkan Nama Pembeli     : ";
    getline(cin >> ws, x.namaPembeli);
    cout << "Masukkan ID Konser        : ";
    getline(cin >> ws, x.idKonser);
    cout << "Masukkan Jumlah Tiket     : ";
    cin >> x.jumlahTiket;
    cout << "Masukkan Status Pembayaran: ";
    getline(cin >> ws, x.statusPembayaran);
    x.totalHarga = 0;
}