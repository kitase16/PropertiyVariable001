#include <iostream>
#include <map>
#include <string>

struct Any {
	typedef int T;
//	types T = nullptr_t;
	T Value = 0;
};
/** /
//template<class T>
//void Change(Any& In, const T& V) {
//	In.T = decltype(V);
//	In.Value = V;
//}

void Change(Any& In,const auto& V){
	In.T = decltype(V);
	In.Value = V;
}
const auto& Seek(Any& In){
	return In.Value;
}
const types& Type(Any& In){
	return In.T;
}
/* */

template<class T,class S = std::string>
class ProperVariable {
public:

	ProperVariable(const T& In):Value(In){}

	Any& operator()(const S& Tag) {
		return Props[Tag];
	}

	void SetProp(const S& Tag, const Any& A) {
		auto it = Props.find(A);
		if (it != Props.end()) { return; }
		Props[Tag] = A;
	}
	const Any& GetProp(const S& Tag) {
		return Props[Tag];
	}

	const Any& operator[](const S& Idx)const {
		return Props[Idx];
	}

	operator T& () {
		return Value;
	}

	const T& operator=(const T& In) {
		Value = In;
		return Value;
	}

protected:
	T Value;
	std::map<S, Any> Props;
};

template<class T,class S>
bool Set(ProperVariable<T, S>& In, T X) {//Where is UFCS. and Types. i need type of Any. 
	In = X;
	return true;
}

int main() {
	ProperVariable<double> PVD = 10.1;

	std::cout << PVD << std::endl;

	std::cout << PVD("HOGE!").Value << std::endl;

	//PVD.SetProp(100);


	return 0;
}