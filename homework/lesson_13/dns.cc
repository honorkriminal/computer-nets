#include "ns3/core-module.h"
#include "ns3/internet-module.h"
#include "ns3/network-module.h"
#include "ns3/csma-module.h"
#include "ns3/bridge-module.h"
#include "ns3/internet-apps-module.h"
#include <iostream>
using namespace ns3;
int main(){
 NodeContainer hosts,sw;hosts.Create(3);sw.Create(2);InternetStackHelper inet;inet.Install(hosts);
 CsmaHelper eth;NetDeviceContainer ports[2];
 for(unsigned i=0;i<3;i++){unsigned s=(i==2?1:0);auto d=eth.Install(NodeContainer(hosts.Get(i),sw.Get(s)));ports[s].Add(d.Get(1));Ipv4AddressHelper a;a.SetBase("192.168.13.0","255.255.255.0",i==2?"0.0.0.5":i==1?"0.0.0.2":"0.0.0.1");a.Assign(NetDeviceContainer(d.Get(0)));}
 auto uplink=eth.Install(sw);for(unsigned i=0;i<2;i++){ports[i].Add(uplink.Get(i));BridgeHelper bridge;bridge.Install(sw.Get(i),ports[i]);}
 auto server=Socket::CreateSocket(hosts.Get(1),UdpSocketFactory::GetTypeId());server->Bind(InetSocketAddress(Ipv4Address::GetAny(),53));
 std::vector<uint8_t> query={0x21,0x24,1,0,0,1,0,0,0,0,0,0,3,'w','w','w',4,'m','e','e','r',4,'t','e','s','t',0,0,1,0,1};
 server->SetRecvCallback(Callback<void,Ptr<Socket>>([query](Ptr<Socket>s){Address peer;auto packet=s->RecvFrom(peer);std::vector<uint8_t>b(packet->GetSize());packet->CopyData(b.data(),b.size());if(b!=query)return;b[2]=0x85;b[3]=0x80;b[7]=1;b.insert(b.end(),{0xc0,12,0,1,0,1,0,1,81,128,0,4,192,168,13,5});s->SendTo(Create<Packet>(b.data(),b.size()),0,peer);}));
 auto client=Socket::CreateSocket(hosts.Get(0),UdpSocketFactory::GetTypeId());client->Bind(InetSocketAddress(Ipv4Address::GetAny(),53001));
 client->SetRecvCallback(Callback<void,Ptr<Socket>>([hosts](Ptr<Socket>s){Address peer;auto packet=s->RecvFrom(peer);std::vector<uint8_t>b(packet->GetSize());packet->CopyData(b.data(),b.size());if(b.size()<16||b[7]!=1)return;auto target=Ipv4Address::Deserialize(&b[b.size()-4]);std::cout<<"DNS server: "<<InetSocketAddress::ConvertFrom(peer).GetIpv4()<<"\nA www.meer.test = "<<target<<"\n";auto ping=PingHelper(target).Install(hosts.Get(0));ping.Start(Seconds(.1));ping.Stop(Seconds(3.9));}));
 Simulator::Schedule(Seconds(1),[=](){client->SendTo(Create<Packet>(query.data(),query.size()),0,InetSocketAddress(Ipv4Address("192.168.13.2"),53));});
 Simulator::Stop(Seconds(6));Simulator::Run();Simulator::Destroy();
}
