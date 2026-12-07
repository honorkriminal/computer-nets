#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/csma-module.h"
#include "ns3/internet-apps-module.h"
#include <iostream>
using namespace ns3;
int main(){
 NodeContainer pc,rt;pc.Create(4);rt.Create(5); InternetStackHelper hosts;hosts.Install(pc);
 RipHelper rip;InternetStackHelper routers;routers.SetRoutingHelper(rip);routers.Install(rt);
 CsmaHelper eth;eth.SetChannelAttribute("DataRate",StringValue("100Mbps"));
 Ipv4AddressHelper ip;
 auto segment=[&](NodeContainer nodes,const char* net,const char* first){ip.SetBase(net,"255.255.255.0",first);return ip.Assign(eth.Install(nodes));};
 auto lan=[&](int h,int router,const char* net){auto devs=eth.Install(NodeContainer(rt.Get(router),pc.Get(h)));ip.SetBase(net,"255.255.255.0");ip.Assign(NetDeviceContainer(devs.Get(0)));ip.SetBase(net,"255.255.255.0","0.0.0.10");auto a=ip.Assign(NetDeviceContainer(devs.Get(1)));Ipv4StaticRoutingHelper sh;sh.GetStaticRouting(pc.Get(h)->GetObject<Ipv4>())->SetDefaultRoute(Ipv4Address((Ipv4Address(net).Get())+1),1);};
 lan(0,0,"192.168.1.0");lan(1,1,"192.168.2.0");lan(2,4,"192.168.3.0");
 segment(rt,"10.9.0.0","0.0.0.1");
 auto ds=eth.Install(NodeContainer(rt.Get(2),rt.Get(3),pc.Get(3)));ip.SetBase("192.168.4.0","255.255.255.0","0.0.0.3");ip.Assign(NetDeviceContainer(ds.Get(0),ds.Get(1)));ip.SetBase("192.168.4.0","255.255.255.0","0.0.0.10");ip.Assign(NetDeviceContainer(ds.Get(2)));
 Ipv4StaticRoutingHelper sh;sh.GetStaticRouting(pc.Get(3)->GetObject<Ipv4>())->SetDefaultRoute(Ipv4Address("192.168.4.3"),1);
 auto ping=PingHelper(Ipv4Address("192.168.4.10")).Install(pc.Get(0));ping.Start(Seconds(40));ping.Stop(Seconds(43.8));Simulator::Stop(Seconds(45));Simulator::Run();Simulator::Destroy();
}
