#pragma once
#pragma once

#include <iostream>
#include <string>
#include "../MuonTra/MuonTra.h" 

using namespace std;


struct DocGia {
    int maThe;             
    string ho;              
    string ten;            
    string phai;            
    int trangThai;          
    PTRMuonTra dsmMuonTra;  
};


struct NodeDocGia {
    DocGia data;
    NodeDocGia* left;
    NodeDocGia* right;
};

typedef NodeDocGia* TreeDocGia;


void initTree(TreeDocGia &t);
NodeDocGia* createNodeDocGia(DocGia dg);
bool insertDocGia(TreeDocGia &t, DocGia dg);
NodeDocGia* searchDocGia(TreeDocGia t, int maThe);
bool deleteDocGia(TreeDocGia &t, int maThe);
void freeTree(TreeDocGia &t);


int generateMaThe(TreeDocGia t);                       
bool kiemTraMuonSach(TreeDocGia t, int maThe);         
void inDanhSachTheoMaThe(TreeDocGia t);                 
void inDanhSachTheoTenHo(TreeDocGia t);                


