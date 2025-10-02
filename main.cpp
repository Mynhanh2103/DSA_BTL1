#include "VectorStore.h"

// Hàm embedding đơn giản: chuyển ký tự thành float (demo)
SinglyLinkedList<float>* simpleEmbedding(const string& text) {
    auto* vec = new SinglyLinkedList<float>();
    for (char c : text) vec->add(static_cast<float>((c % 96) / 10.0)); 
    return vec;
}
int main() {
    // Student can use this main function to do some basic testing
    cout<<"Nhap vao so chieu vecto co dinh: ";
    int n;
    cin>>n;
    VectorStore store(n, simpleEmbedding);
    bool running = true;

    while (running) {
        cout << "\n=== VECTOR STORE MENU ===\n"
             << "1. Them van ban\n"
             << "2. Xem danh sach hien co\n"
             << "3. Tim vector gan nhat\n"
             << "4. Tim top-k vector gan nhat\n"
             << "5. Xoa van ban theo index\n"
             << "6. Cap nhat van ban theo index\n"
             << "7. Xoa toan bo du lieu\n"
             << "0. Thoat\n"
             << "=========================\n"
             << "Nhap lua chon: ";
        try{
            int choice;
            cin >> choice;
            cin.ignore();
            switch (choice)
            {
            case 1: {
                string text;
                cout << "Nhap van ban: ";
                getline(cin, text);
                store.addText(text);
                cout << "Da them van ban thanh cong!\n";
                break;
            }
            case 2: {
                cout << "=== Danh sach hien co ===\n";
                if (store.empty()) cout << "(Trong)\n";
                else {
                    store.forEach([](SinglyLinkedList<float>& vec, int id, string& raw) {
                        cout << "ID: " << id << " | Raw: " << raw << " | Vector: ";
                        for (auto it = vec.begin(); it != vec.end(); ++it) cout << *it << " ";
                        cout << "\n";
                    });
                }
                break;
            }
            case 3: {
                string query;
                cout << "Nhap query: ";
                getline(cin, query);
                cout << "Chon metric (1=cosine, 2=euclidean, 3=manhattan): ";
                int mChoice;
                cin >> mChoice;
                cin.ignore();
                string metric = (mChoice == 2 ? "euclidean" : (mChoice == 3 ? "manhattan" : "cosine"));
                auto* queryVec = simpleEmbedding(query);
                int idx = store.findNearest(*queryVec, metric);
                cout << "Gan nhat: ID " << idx << " | Raw: " << store.getRawText(idx) << "\n";
                delete queryVec;
                break;
            }
            case 4: {
                string query;
                cout << "Nhap query: ";
                getline(cin, query);
                cout << "Chon metric (1=cosine, 2=euclidean, 3=manhattan): ";
                int meChoice;
                cin >> meChoice;
                cin.ignore();
                string metric ;
                if(meChoice == 1) metric = "cosine";
                else if(meChoice == 2) metric = "euclidean";
                else if(meChoice == 3) metric = "manhattan";
                else throw invalid_metric("metric_error");
                int k;
                cout << "Nhap k: ";
                cin >> k;
                cin.ignore();
                auto* queryVector = simpleEmbedding(query);
                int* topK = store.topKNearest(*queryVector, k, metric);
                cout << "Top-" << k << " ket qua:\n";
                for (int i = 0; i < k; i++)
                    cout << "Rank " << (i + 1) << ": ID " << store.getId(topK[i]) << " | Raw: " << store.getRawText(topK[i]) << "\n";
                delete[] topK;
                delete queryVector;
                break;
            }
            case 5: {
                int idx;
                cout << "Nhap index can xoa: ";
                cin >> idx;
                cin.ignore();
                if (store.removeAt(idx)) cout << "Da xoa!\n";
                break;
            }
            case 6: {
                int index;
                string newText;
                cout << "Nhap index can cap nhat: ";
                cin >> index;
                cin.ignore();
                cout << "Nhap van ban moi: ";
                getline(cin, newText);
                if (store.updateText(index, newText)) cout << "Cap nhat thanh cong!\n";
                break;
            }
            case 7: {
                store.clear();
                cout<<"Da xoa toan bo du lieu vector trong kho\n";
                break;
            }
            case 0: {
                running = 0;
                cout<<"Thoat khoi chuong trinh.\n";
                break;
            }
            default:{
                cout<<"Lua chon khong hop le\n";
                break;
            }
        }
        } catch (const invalid_metric& e) {
            cerr << "Loi metric: " << e.what() << "\n";
        } catch (const invalid_k_value& e) {
            cerr << "Loi k: " << e.what() << "\n";
        } catch (const exception& e) {
            cerr << "Loi khac: " << e.what() << "\n";
        }
    }
    return 0;
}