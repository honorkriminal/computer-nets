#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/applications-module.h"
#include "ns3/internet-apps-module.h"
#include "ns3/csma-module.h"
#include "ns3/bridge-module.h"
using namespace ns3;
int main() {
    NodeContainer pc,sw; pc.Create(8);sw.Create(2);
    InternetStackHelper stack;stack.Install(pc);
    CsmaHelper eth;eth.SetChannelAttribute("DataRate",StringValue("100Mbps"));
    eth.SetChannelAttribute("Delay",TimeValue(MicroSeconds(2)));
    NetDeviceContainer ports[2],ends;
    for(unsigned i=0;i<8;i++){
        auto cable=eth.Install(NodeContainer(pc.Get(i),sw.Get(i/4)));ends.Add(cable.Get(0));ports[i/4].Add(cable.Get(1));
    }
    auto hub=eth.Install(sw); // Shared Ethernet segment models the repeater between switches.
    for(unsigned i=0;i<2;i++){ports[i].Add(hub.Get(i));BridgeHelper bridge;bridge.Install(sw.Get(i),ports[i]);}
    Ipv4AddressHelper ip;ip.SetBase("192.168.6.0","255.255.255.0");auto addr=ip.Assign(ends);
    eth.EnablePcap("traffic.pcap",ends.Get(0),true,true);
    auto ping=PingHelper(addr.GetAddress(7)).Install(pc.Get(0));ping.Start(Seconds(1));ping.Stop(Seconds(4.8));
    auto sink=PacketSinkHelper("ns3::TcpSocketFactory",InetSocketAddress(Ipv4Address::GetAny(),8080)).Install(pc.Get(7));sink.Start(Seconds(.1));
    BulkSendHelper send("ns3::TcpSocketFactory",InetSocketAddress(addr.GetAddress(7),8080));send.SetAttribute("MaxBytes",UintegerValue(128));send.Install(pc.Get(0)).Start(Seconds(5));
    auto rx=Socket::CreateSocket(pc.Get(7),UdpSocketFactory::GetTypeId());rx->Bind(InetSocketAddress(Ipv4Address::GetAny(),53));
    auto tx=Socket::CreateSocket(pc.Get(0),UdpSocketFactory::GetTypeId());tx->Bind(InetSocketAddress(addr.GetAddress(0),53001));
    Simulator::Schedule(Seconds(6),[=](){uint8_t dns[]={0x42,1,1,0,0,1,0,0,0,0,0,0,3,'w','w','w',4,'m','e','e','r',4,'t','e','s','t',0,0,1,0,1};tx->SendTo(Create<Packet>(dns,sizeof(dns)),0,InetSocketAddress(addr.GetAddress(7),53));});
    Simulator::Stop(Seconds(7));Simulator::Run();Simulator::Destroy();
}
