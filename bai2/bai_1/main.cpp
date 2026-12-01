#include<bits/stdc++.h>
using namespace std;
class HoaDon;
class NguoiBan{
	string hoTen;
	int maNguoiBan;
	string diaChi;
	int maThue;
	public:
		NguoiBan();
		void nhap();
		void in();
		friend class HoaDon;
};
NguoiBan::NguoiBan(){
	hoTen = "";
	maNguoiBan = 0;
	diaChi = "";
	maThue = 0;
}
void NguoiBan::nhap(){
	cout<<"Nhap ten nguoi ban: ";cin>>hoTen;
	cout<<"\nNhap ma nguoi ban: ";cin>>maNguoiBan;
	cout<<"\nNhap dia chi nguoi ban: ";cin>>diaChi;
	cout<<"\nNhap ma thue nguoi ban: ";cin>>maThue;
}
void NguoiBan::in(){
	cout<<"\nHo ten: "<<hoTen;
	cout<<"\nDia chi: "<<diaChi;
	cout<<"\nMa nguoi ban: "<<maNguoiBan;
	cout<<"\nMa thue: "<<maThue;
}

class NguoiMua{
	string hoTen;
	int maMua;
	string diaChi;
	int sdt;
	public:
		NguoiMua();
		void nhap();
		void in();
		void nhapMatHang();
		void inMatHang();
		friend class HoaDon;
};
NguoiMua::NguoiMua(){
	hoTen = "";
	maMua = 0;
	diaChi = "";
	sdt = 0;
}
void NguoiMua::nhap(){
	cout<<"Nhap ten nguoi mua: ";cin>>hoTen;
	cout<<"\nNhap ma nguoi mua: ";cin>>maMua;
	cout<<"\nNhap dia chi nguoi mua: ";cin>>diaChi;
	cout<<"\nNhap ma thue nguoi mua: ";cin>>sdt;
}
void NguoiMua::in(){
	cout<<"\nHo ten: "<<hoTen;
	cout<<"\nDia chi: "<<diaChi;
	cout<<"\nMa nguoi mua: "<<maMua;
	cout<<"\nSdt: "<<sdt;
}
class MatHang{
	string tenHang;
	int soLuong;
	string donViTinh;
	double donGia;
	public:
		MatHang();
		void nhapMatHang();
		void inMatHang();
		double thanhTien(){
			return soLuong*donGia;
		}
		friend class HoaDon;
};
MatHang::MatHang(){
	tenHang = "";
	soLuong = 0;
	donViTinh = "";
	donGia = 0;
}
void MatHang::nhapMatHang(){
	cout<<"Nhap ten mat hang: ";cin>>tenHang;
	cout<<"\nSo luong mat hang: ";cin>>soLuong;
	cout<<"\nNhap don gia mat hang: ";cin>>donGia;
	cout<<"\nNhap don vi tinh: ";cin>>donViTinh;
}
void MatHang::inMatHang(){
	cout<<"\nIn ten mat hang: "<<tenHang;
	cout<<"\nSo luong mat hang: "<<soLuong;
	cout<<"\nDon gia mat hang: "<<donGia;
	cout<<"\nDon vi tinh: "<<donViTinh;
}
class HoaDon{
	NguoiBan x;
	NguoiMua y;
	int soLoaiMatHang;
	MatHang *a;
	public:
		HoaDon();
		void nhap();
		void in();
		int tongTien(){
			int tong=0;
			for(int i=0;i<soLoaiMatHang;i++){
				tong+=a[i].thanhTien();
			}
			return tong;
		}
		void SapXepTheoTen();
};
HoaDon::HoaDon(){
	soLoaiMatHang=0;
	a = NULL;
}
void HoaDon::nhap(){
	cout<<"Nhap thong tin nguoi ban: \n";
	x.nhap();
	cout<<"Nhap thong tin nguoi mua: \n";
	y.nhap();
	cout<<"Nhap so loai mat hang: \n";
	cin>>soLoaiMatHang;
	a= new MatHang[soLoaiMatHang];
	for(int i = 0;i<soLoaiMatHang;i++){
		a[i].nhapMatHang();
	}
}
void HoaDon::in(){
	cout<<"Thong tin nguoi ban";
	for(int i = 0;i<soLoaiMatHang;i++){
		a[i].inMatHang();
	}
}
void HoaDon::SapXepTheoTen(){
	for(int i=0;i<soLoaiMatHang-1;i++)
		for(int j=i+1;j<soLoaiMatHang;j++){
			if(a[i].tenHang>a[j].tenHang){
				MatHang tam=a[i];
				a[i]=a[j];
				a[j]=tam;
			}
		}
}
int main(){
	HoaDon hd;
	hd.nhap();
	hd.SapXepTheoTen();
	hd.in();
	cout<<"\nTong tien hoa don:"<<hd.tongTien();
	return 0;
}
