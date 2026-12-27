#include<bits/stdc++.h>
using namespace std;
class DocumentExporter{
    public:
    virtual void exportFile(string data) = 0;
    virtual ~DocumentExporter() = default;
};
class PDFExporter:public DocumentExporter{
    public:
    void exportFile(string data)override{
        cout<<"Exporting the data in PDF format"<<endl;
        cout<<data<<endl;
    }
};
class ExcelExporter:public DocumentExporter{
    public:
    void exportFile(string data)override{
        cout<<"Exporting the data in EXcel format"<<endl;
        cout<<data<<endl;
    }
};
class CSVExporter:public DocumentExporter{
    public:
    void exportFile(string data)override{
        cout<<"Exporting the data in CSV format"<<endl;
        cout<<data<<endl;
    }
};
class IExporterFactory{
    public:
    virtual unique_ptr<DocumentExporter> CreateExporter() = 0;
    void exportFile(string data){
        unique_ptr<DocumentExporter> exporter = CreateExporter();
        exporter->exportFile(data);
    }
    virtual ~IExporterFactory() = default;
};
class PDFExporterFactory:public IExporterFactory{
    public:
    unique_ptr<DocumentExporter> CreateExporter() override{
        return make_unique<PDFExporter>();
    }
};
class ExcelExporterFactory:public IExporterFactory{
    public:
    unique_ptr<DocumentExporter> CreateExporter() override{
        return make_unique<ExcelExporter>();
    }
};
class CSVExporterFactory:public IExporterFactory{
    public:
    unique_ptr<DocumentExporter> CreateExporter()override {
        return make_unique<CSVExporter>();
    }
};

unique_ptr<IExporterFactory> getType(){
    while(true){
        int type;
        cin>>type;
        switch (type)
        {
        case 1:
            return make_unique<PDFExporterFactory>();
        case 2:
            return make_unique<ExcelExporterFactory>();
        case 3:
            return make_unique<CSVExporterFactory>();
        default:
            cout<<"enter valid option or ctrl + c to exit "<<endl;
            break;
        }
    }
}
void client(){
    cout<<"select export type "<<endl;
    cout<<"1: PDF "<<endl<<"2:Excel "<<endl<<"3: CSV"<<endl;
    unique_ptr<IExporterFactory> absFactory = getType();
    string data;
    cout<<"enter data to be export "<<endl;
    getline(cin>>ws,data);
    absFactory->exportFile(data);
}
int main(){
    unique_ptr<IExporterFactory> absFactory;
    client();
}