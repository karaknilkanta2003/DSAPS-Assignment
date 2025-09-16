#include <iostream>
using namespace std;

struct SegmentTree {
    int n;
    long long *maxh, *lazy;

    SegmentTree(int n, long long *maxhArr, long long *lazyArr) {
        this->n = n;
        maxh = maxhArr;
        lazy = lazyArr;
        int size = 4*n;
        for (int i=0; i<size; i++) {
            maxh[i] = 0;
            lazy[i] = 0;
        }
    }

    void push(int idx, int l, int r) {
        if (lazy[idx] > 0) {
            if (lazy[idx] > maxh[idx]) maxh[idx] = lazy[idx];
            if (l+1 < r) {
                if (lazy[idx] > lazy[2*idx]) lazy[2*idx] = lazy[idx];
                if (lazy[idx] > lazy[2*idx+1]) lazy[2*idx+1] = lazy[idx];
            }
            lazy[idx] = 0;
        }
    }

    void update(int ql, int qr, long long h, int idx=1, int l=0, int r=-1) {
        if (r == -1) r = n;
        push(idx, l, r);
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            if (h > lazy[idx]) lazy[idx] = h;
            push(idx, l, r);
            return;
        }
        int mid = (l+r)/2;
        update(ql, qr, h, 2*idx, l, mid);
        update(ql, qr, h, 2*idx+1, mid, r);
        maxh[idx] = (maxh[2*idx] > maxh[2*idx+1]) ? maxh[2*idx] : maxh[2*idx+1];
    }

    void collect(int *coords, int idx, int l, int r, long long &prevh) {
        push(idx, l, r);
        if (l+1 == r) {
            long long h = maxh[idx];
            if (h != prevh) {
                cout << coords[l] << " " << h << "\n";
                prevh = h;
            }
            //cout<<endl;
            return;
        }
        int mid = (l+r)/2;
        collect(coords, 2*idx, l, mid, prevh);
        collect(coords, 2*idx+1, mid, r, prevh);
    }
};

// ---------------- MergeSort ----------------
void mergeArr(int arr[], int tmp[], int l, int m, int r) {
    int i=l, j=m+1, k=l;
    while (i<=m && j<=r) {
        if (arr[i] <= arr[j]) tmp[k++] = arr[i++];
        else tmp[k++] = arr[j++];
    }
    while (i<=m) tmp[k++] = arr[i++];
    while (j<=r) tmp[k++] = arr[j++];
    for (int p=l; p<=r; p++) arr[p] = tmp[p];
}
void mergeSort(int arr[], int l, int r, int tmp[]) {
    if (l>=r) return;
    int m=(l+r)/2;
    mergeSort(arr,l,m,tmp);
    mergeSort(arr,m+1,r,tmp);
    mergeArr(arr,tmp,l,m,r);
}

// ---------------- Dedup ----------------
int dedup(int arr[], int n) {
    if (n<=0) return 0;
    int w=1;
    for (int i=1;i<n;i++) {
        if (arr[i]!=arr[w-1]) arr[w++] = arr[i];
    }
    return w;
}

// ---------------- lowerBound ----------------
int lowerBound(int arr[], int n, int x) {
    int l=0, r=n-1, ans=n;
    while (l<=r) {
        int m=(l+r)/2;
        if (arr[m]>=x) { ans=m; r=m-1; }
        else l=m+1;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    const int MAXQ = 100000;
    int opType[MAXQ], opL[MAXQ], opR[MAXQ];
    long long opH[MAXQ];
    int coords[2*MAXQ], tmpCoords[2*MAXQ];
    int coordCount = 0;

    // read queries
    for (int i=0;i<q;i++) {
        int t; cin >> t;
        opType[i] = t;
        if (t==0) {
            int l,r; long long h;
            cin >> l >> r >> h;
            opL[i]=l; opR[i]=r; opH[i]=h;
            coords[coordCount++] = l;
            coords[coordCount++] = r;
        }
    }

    // coordinate compression
    mergeSort(coords,0,coordCount-1,tmpCoords);
    int uniqCount = dedup(coords,coordCount);
    int M = uniqCount;

    // segment tree
    static long long tree[4*2*MAXQ], lazy[4*2*MAXQ];
    SegmentTree seg(M,tree,lazy);

    for (int i=0;i<q;i++) {
        if (opType[i]==0) {
            int l = lowerBound(coords,M,opL[i]);
            int r = lowerBound(coords,M,opR[i]);
            if (l<r) seg.update(l,r,opH[i]);
        } else {
            if (M==0) { cout<<"0 0\n"; continue; }
            long long prevh=-1;
            seg.collect(coords,1,0,M,prevh);
        }
    }
    return 0;
}
