
#include "mfast.h"
#include "defs.h"
#include "puma_template.h"
#include "GeneralDB.h"
#include "utilities.h"

using namespace std;
using namespace puma_template;



void GeneralDB::Write()
{
	WriteChannelTable();
	WriteMDSecurityList();
	WriteRelatedSym();
	WriteApplIDs();
	WriteFeedTypes();
	WriteSecurityAltIDs();
	WriteSecurityUnderlyings();
	WriteInstrAttrib();
	WriteTickRules();
	WriteLegs();
	WriteLots();
	WriteMDSnapshot();
	WriteMDSnapshotEntries();
	WriteSnapshorMDEntryUnderlyings();
	WriteIncremental();
	WriteMDIncrementalEntries();
	WriteMDIncrementalEntryUnderlyings();
}

void GeneralDB::OnMessage(uint32_t channelID, const mfast::message_cref& ref)
{
	uint32_t msgID = ref.id();

	switch (msgID)
	{
	case MDSecurityList_155_ID:
		AddSecurity(channelID, ref);
		break;
	case  MDSnapshotFullRefresh_153_ID:
		 AddMDSnapshot(channelID, ref);
		break;
	case  MDIncRefresh_152_ID:
		AddIncremental(channelID, ref);
		break;

	default:
		break;
	}
}

// Instruments
void GeneralDB::AddSecurity(uint32_t channelID, const mfast::message_cref& ref)
{

	MDSecurityList_155_cref SecRef = (MDSecurityList_155_cref)ref;
	MDSecurityList_155_cref::RelatedSym_cref rs = SecRef.get_RelatedSym();

	rcdMDSecurityList rcd;

	rcd.ID = get_id();
	rcd.ChannelID = channelID;
	rcd.MsgSeqNum = SecRef.get_MsgSeqNum().value();
	rcd.SendingTime = (string)SecRef.get_SendingTime().value();
	rcd.TotNoRelatedSym = SecRef.get_TotNoRelatedSym().value();
	rcd.LastFragment = (string)SecRef.get_LastFragment().value();
	rcd.NoRelatedSym = rs.size();

	tblMDSecurityList.push_back(rcd);

	AddRelatedSym(rcd.ID, ref);
	
}

void GeneralDB::AddRelatedSym(uint32_t parentID, const mfast::message_cref& ref)
{
	MDSecurityList_155_cref SecRef = (MDSecurityList_155_cref)ref;
	MDSecurityList_155_cref::RelatedSym_cref rs = SecRef.get_RelatedSym();

	rcdRelatedSym rcd;	
	rcd.ParentID = parentID;

	
	size_t sz = rs.size();

	for (size_t i = 0; i < sz; i++)
	{
		rcd.ID = get_id();
		rcd.SecurityID = rs[i].get_SecurityID().value();
		rcd.Symbol = (string)rs[i].get_Symbol().value();
		rcd.NoApplIDs = rs[i].get_ApplIDs().size();
		rcd.NoSecurityAltIDs = rs[i].get_SecurityAltIDs().size();					// optional
		rcd.NoUnderlyings = rs[i].get_Underlyings().size();							// opt
		rcd.ImpliedMarketIndicator = rs[i].get_ImpliedMarketIndicator().value();	//opt
		rcd.NoInstrAttrib = rs[i].get_InstrAttrib().size();							// opt
		rcd.NoTickRules = rs[i].get_TickRules().size();								// opt
		rcd.NoLegs = rs[i].get_Legs().size();										// opt
		rcd.SecurityUpdateAction = (string)rs[i].get_SecurityUpdateAction().value();
		rcd.NoLots = rs[i].get_Lots().size();										// opt
		rcd.MinPriceIncrement = rs[i].get_MinPriceIncrement().value().convert_to<double>();			// opt
		rcd.TickSizeDenominator = rs[i].get_TickSizeDenominator().value();			// opt
		rcd.PriceDevisor = rs[i].get_PriceDivisor().value().convert_to<double>();	// opt
		rcd.MinOrderQty = rs[i].get_MinOrderQty().value();							// opt
		rcd.MaxOrderQty = rs[i].get_MaxOrderQty().value();							// opt
		rcd.MultiLegModel = rs[i].get_MultiLegModel().value();						// opt
		rcd.MultiLegPriceMethod = rs[i].get_MultiLegPriceMethod().value();			// opt
		rcd.Currency = (string)rs[i].get_Currency().value();						// opt
		rcd.SettlCurrency = (string)rs[i].get_SettlCurrency().value();				// opt
		rcd.Product = rs[i].get_Product().value();
		rcd.SecurityType = (string)rs[i].get_SecurityType().value();
		rcd.SecuritySubType =(string)rs[i].get_SecuritySubType().value();
		rcd.SecurityStrategyType = (string)rs[i].get_SecurityStrategyType().value();	// opt
		rcd.Asset = (string)rs[i].get_Asset().value();								// opt
		rcd.SecurityDesc = (string)rs[i].get_SecurityDesc().value();
		rcd.NoShareIssued = rs[i].get_NoShareIssued().value();						// opt
		rcd.MaturityDate = rs[i].get_MaturityDate().value();						// opt
		rcd.MaturityMonthYear = rs[i].get_MaturityMonthYear().value();				// opt
		rcd.StrikePrice = rs[i].get_StrikePrice().value().convert_to<double>();		// opt
		rcd.StrikeCurrency = (string)rs[i].get_StrikeCurrency().value();			// opt
		rcd.ExcerciseStyle = rs[i].get_ExerciseStyle().value();						// opt
		rcd.PutOrCalll = rs[i].get_PutOrCall().value();								// opt
		rcd.ContractMultipler = rs[i].get_ContractMultiplier().value().convert_to<double>();			//opt
		rcd.ContractSettlMonth = rs[i].get_ContractSettlMonth().value();			//opt
		rcd.CFICode = (string)rs[i].get_CFICode().value();;
		rcd.CountryOfIssue = (string)rs[i].get_CountryOfIssue().value();;
		rcd.IssueDate = rs[i].get_IssueDate().value();
		rcd.DatedDate = rs[i].get_DatedDate().value();								// opt
		rcd.StartDate = rs[i].get_StartDate().value();								// opt
		rcd.EndDate = rs[i].get_EndDate().value();									// opt
		rcd.SettlType = (string)rs[i].get_SettlType().value();						// opt
		rcd.SettlDate = rs[i].get_SettlDate().value();								// opt
		rcd.SecurityValidityTimestamp = rs[i].get_SecurityValidityTimestamp().value();
		rcd.MarketSegmentID = (string)rs[i].get_MarketSegmentID().value();			// opt
		rcd.GovernanceIndicator = (string)rs[i].get_GovernanceIndicator().value();		// opt
		rcd.CorporateActionEventID = rs[i].get_CorporateActionEventID().value();    // opt
		rcd.SecurityGroup = (string)rs[i].get_SecurityGroup().value();
		rcd.SecurityMatchType = rs[i].get_SecurityMatchType().value();				// opt
		rcd.MinCrossQty = rs[i].get_MinCrossQty().value();							// opt

		tblRelatedSym.push_back(rcd);

		if (rcd.NoApplIDs != 0)
		{
			ApplIDs_ref r = rs[i].get_ApplIDs();
			AddApplIDs(rcd.ID, r);
		}

		if (rcd.NoSecurityAltIDs != 0)
		{
			SecurityAltIDs_ref r = rs[i].get_SecurityAltIDs();
			AddSecurityAltIDs(rcd.ID, r);
		}

		if (rcd.NoUnderlyings != 0)
		{
			auto r = rs[i].get_Underlyings();
			AddSecurityUnderlyings(rcd.ID, r);
		}

		if (rcd.NoInstrAttrib != 0)
		{
			auto r = rs[i].get_InstrAttrib();
			AddInstrAttrib(rcd.ID, r);
		}

		if (rcd.NoTickRules != 0)
		{
			auto r = rs[i].get_TickRules();
			AddTickRules(rcd.ID, r);
		}

		if (rcd.NoLegs != 0)
		{
			auto r = rs[i].get_Legs();
			AddLegs(rcd.ID, r);
		}

		if (rcd.NoLots != 0)
		{
			auto r = rs[i].get_Lots();
			AddLots(rcd.ID, r);
		}
	}

	
}

void GeneralDB::AddApplIDs(uint32_t parentID, const ApplIDs_ref& ref)
{
	
	rcdApplID rcd;
	rcd.ParentID = parentID;

	size_t sz = ref.size();

	for (size_t i = 0; i < sz; i++)
	{
		rcd.ID = get_id();		
		rcd.ApplID = (string)ref[i].get_ApplID().value();
		rcd.NoFeedTypes = ref[i].get_FeedTypes().size();

		tblApplIDs.push_back(rcd);

		if (rcd.NoFeedTypes != 0)
		{
			FeedTypes_ref r = ref[i].get_FeedTypes();
			AddFeedTypes(rcd.ID, r);
		}

	}
	
}

void GeneralDB::AddFeedTypes(uint32_t parentID, const FeedTypes_ref& feedTypes)
{

	rcdFeedType rcd;
	rcd.ParentID = parentID;

	for (auto ft : feedTypes)
	{

		rcd.ID = get_id();		
		rcd.MDFeedType = (string)ft.get_MDFeedType().value();
		rcd.MarketDepth = ft.get_MarketDepth().value();
		

		tblFeedTypes.push_back(rcd);

	}

}

void GeneralDB::AddSecurityAltIDs(uint32_t parentID, const SecurityAltIDs_ref& ref)
{
	rcdSecurityAltID rcd;
	rcd.ParentID = parentID;

	size_t sz = ref.size();

	for (uint32_t i = 0; i < sz; i++)
	{
		rcd.ID = get_id();
		rcd.SecurityAltID = (string)ref[i].get_SecurityAltID().value();
		rcd.SecurityAltIDSource = (string)ref[i].get_SecurityAltIDSource().value();

		tblSecurityAltIDs.push_back(rcd);

	}

}

void GeneralDB::AddSecurityUnderlyings(uint32_t parentID, const Underlyings_ref& ref)
{
	rcdSecurityUnderlying rcd;
	rcd.ParentID = parentID;

	size_t sz = ref.size();

	for (uint32_t i = 0; i < sz; i++)
	{
		rcd.ID = get_id();
		rcd.UnderlyingSymbol = (string)ref[i].get_UnderlyingSymbol().value();
		rcd.UnderlyingSecurityID = ref[i].get_UnderlyingSecurityID().value();
		rcd.IndexPct = ref[i].get_IndexPct().value().convert_to<double>();
		rcd.IndexTheoreticalQty = ref[i].get_IndexTheoreticalQty().value().convert_to<double>();

		tblSecurityUnderlyings.push_back(rcd);

	}




}

void GeneralDB::AddInstrAttrib(uint32_t parentID, const Attribs_ref& ref)
{
	rcdInstrAttrib rcd;
	rcd.ParentID = parentID;

	size_t sz = ref.size();

	for (uint32_t i = 0; i < sz; i++)
	{
		rcd.ID = get_id();
		rcd.InstrAttribType = ref[i].get_InstAttribType().value();
		rcd.InstrAttribValue = (string)ref[i].get_InstAttribValue().value();

		tblInstrAttribs.push_back(rcd);

	}


}

void GeneralDB::AddTickRules(uint32_t parentID, const TickRules_ref& ref)
{

	rcdTickRule rcd;
	rcd.ParentID = parentID;

	size_t sz = ref.size();

	for (uint32_t i = 0; i < sz; i++)
	{
		rcd.ID = get_id();
		rcd.StartTickPriceRange = ref[i].get_StartTickPriceRange().value().convert_to<double>();
		rcd.EndTickPriceRange = ref[i].get_EndTickPriceRange().value().convert_to<double>();
		rcd.TickIncrement = ref[i].get_TickIncrement().value().convert_to<double>();
		rcd.TickRuleType = ref[i].get_TickRuleType().value();		

		tblTickRules.push_back(rcd);

	}


}

void GeneralDB::AddLegs(uint32_t parentID, const Legs_ref& ref)
{
	rcdLeg rcd;
	rcd.ParentID = parentID;

	size_t sz = ref.size();

	for (uint32_t i = 0; i < sz; i++)
	{
		rcd.ID = get_id();
		rcd.LegSymbol = (string)ref[i].get_LegSymbol().value();
		rcd.LegSecurityID = ref[i].get_LegSecurityID().value();
		rcd.LegRatioQty = ref[i].get_LegRatioQty().value().convert_to<double>();
		rcd.LegSecurityType = (string)ref[i].get_LegSecurityType().value();
		rcd.LegSide = ref[i].get_LegSide().value();

		tblLegs.push_back(rcd);

	}

}

void GeneralDB::AddLots(uint32_t parentID, const Lots_ref& ref)
{
	rcdLot rcd;
	rcd.ParentID = parentID;

	size_t sz = ref.size();

	for (uint32_t i = 0; i < sz; i++)
	{
		rcd.ID = get_id();
		rcd.LotType = ref[i].get_LotType().value();
		rcd.MinLotSize = ref[i].get_MinLotSize().value();

		tblLots.push_back(rcd);

	}
}

// Snapshots
void GeneralDB::AddMDSnapshot(uint32_t channelID, const mfast::message_cref& ref)
{
	MDSnapshotFullRefresh_153_cref snpRef = (MDSnapshotFullRefresh_153_cref)ref;
	MDSnapshotFullRefresh_153_cref::MDEntries_cref re = snpRef.get_MDEntries();

	rcdMDSnapshotFullRefresh_153 rcd;

	rcd.ID = get_id();
	rcd.ChannelID = channelID;
	rcd.MsgSeqNum = snpRef.get_MsgSeqNum().value();
	rcd.SendingTime = snpRef.get_SendingTime().value();
	rcd.LastMsgSeqNumProcessed = snpRef.get_LastMsgSeqNumProcessed().value();
	rcd.TotNumReports = snpRef.get_TotNumReports().value();
	rcd.TradeDate = snpRef.get_TradeDate().value();
	rcd.MDReqID = (string)snpRef.get_MDReqID().value();
	rcd.MarketDepth = snpRef.get_MarketDepth().value();
	rcd.RptSeq = snpRef.get_RptSeq().value();
	rcd.SecurityID = snpRef.get_SecurityID().value();
	rcd.NoMDEntries = re.size();

	tblMDSnapshotFullRefresh.push_back(rcd);
	
	AddSnapshotMDEntries(rcd.ID, re);

}

void GeneralDB::AddSnapshotMDEntries(uint32_t parentID, const MDSnapshotEntries_ref& ref)
{

	size_t sz = ref.size();
	rcdMDSnapshotEntry_153 se;

	se.ParentID = parentID;

	for (size_t i = 0; i < sz; i++)
	{
		se.ID = get_id();
		se.MDEntryType = (string)ref[i].get_MDEntryType().value();
		se.Currency  = (string)ref[i].get_Currency().value();
		se.MDEntryPx = ref[i].get_MDEntryPx().present() ? ref[i].get_MDEntryPx().value().convert_to<double>() : -1;
		se.MDEntryInterestRate = ref[i].get_MDEntryInterestRate().value().convert_to<double>();
		se.IndexSeq = ref[i].get_IndexSeq().value();
		se.MDEntrySize = ref[i].get_MDEntrySize().present() ? ref[i].get_MDEntrySize().value() : -1;
		se.TradeVolume = ref[i].get_TradeVolume().value();
		se.MDEntryDate = ref[i].get_MDEntryDate().value();
		se.MDEntryTime = (string)ref[i].get_MDEntryTime().value();
		se.MDInsertDate = ref[i].get_MDInsertDate().value();
		se.MDInsertTime = ref[i].get_MDInsertTime().value();
		se.TickDirection = (string)ref[i].get_TickDirection().value();
		se.NetChgPrevDay = ref[i].get_NetChgPrevDay().value().convert_to<double>();
		se.MDStreamID = (string)ref[i].get_MDStreamID().value();
		se.PriceDelta = ref[i].get_PriceDelta().value().convert_to<double>();
		se.FirstPx = ref[i].get_FirstPx().value().convert_to<double>();
		se.LastPx = ref[i].get_LastPx().value().convert_to<double>();
		se.PriceType = (string)ref[i].get_PriceType().value();
		se.TradingSessionSubID = (string)ref[i].get_TradingSessionSubID().value();
		se.SecurityTradingStatus = ref[i].get_SecurityTradingStatus().value();
		se.TradSesOpenTime = ref[i].get_TradSesOpenTime().value();
		se.TradingSessionID = ref[i].get_TradingSessionID().value();
		se.SecurityTradingEvent = ref[i].get_SecurityTradingEvent().value();
		se.TradeCondition = (string)ref[i].get_TradeCondition().value();
		se.OpenCloseSettlFlag = ref[i].get_OpenCloseSettlFlag().value();
		se.OrderID = (string)ref[i].get_OrderID().value();
		se.TradeID = (string)ref[i].get_TradeID().value();
		se.MDEntryParty = GetMDEntryParty(ref[i]);   // buyer or seller
		se.QuoteCondition = (string)ref[i].get_QuoteCondition().value();
		se.NumberOfOrders = ref[i].get_NumberOfOrders().value();
		se.MDEntryPositionNo = ref[i].get_MDEntryPositionNo().value();
		se.SellerDays = ref[i].get_SellerDays().value();
		se.SettPriceType = ref[i].get_SettPriceType().value();
		se.LastTradeDate = ref[i].get_LastTradeDate().value();
		se.PriceAdjustmentMethod = ref[i].get_PriceAdjustmentMethod().value();
		se.PriceLimitType = ref[i].get_PriceLimitType().value();
		se.LowLimitPrice = ref[i].get_LowLimitPrice().present() ? ref[i].get_LowLimitPrice().value().convert_to<double>() : -1;
		se.HighLimitPrice = ref[i].get_HighLimitPrice().present() ? ref[i].get_HighLimitPrice().value().convert_to<double>() : -1;
		se.PriceBandMidpointPriceType = ref[i].get_PriceBandMidpointPriceType().value();
		se.AvgDailyTradedQty = ref[i].get_AvgDailyTradedQty().value();
		se.ExpireDate = ref[i].get_ExpireDate().value();
		se.EarlyTermination = ref[i].get_EarlyTermination().value();
		se.BTBCertIndicator = ref[i].get_BTBCertIndicator().value();
		se.BTBContractInfo = ref[i].get_BTBContractInfo().value();
		se.BTBGraceDate = ref[i].get_BTBGraceDate().value();
		se.MaxTradeVol = ref[i].get_MaxTradeVol().value();
		se.PriceBandType = (string)ref[i].get_PriceBandType().value();		
		se.NoUnderlyings = ref[i].get_Underlyings().size();


		tblMDSnapshotEntries.push_back(se);


		if (se.NoUnderlyings != 0)
		{
			auto r = ref[i].get_Underlyings();
			AddSnapshotUnderlyings(se.ID, r);
		}
	}


}

void GeneralDB::AddSnapshotUnderlyings(uint32_t parentID, SnapUnderlyings_ref& ref)
{


	rcdMDEntryUnderlying rcd;
	rcd.ParentID = parentID;

	size_t sz = ref.size();

	for (uint32_t i = 0; i < sz; i++)
	{
		rcd.ID = get_id();
		rcd.UnderlyingSecurityID = ref[i].get_UnderlyingSecurityID().value();
		rcd.UnderlyingPx = ref[i].get_UnderlyingSecurityID().present() ? ref[i].get_UnderlyingPx().value().convert_to<double>() :  -1;
		rcd.UnderlyingPxType = ref[i].get_UnderlyingPxType().value();
	
		tblMDSnapshotEntryUnderlyings.push_back(rcd);

	}

}

void GeneralDB::AddIncremental(uint32_t channelID, const mfast::message_cref& ref)
{
	MDIncRefresh_152_cref incrRef = (MDIncRefresh_152_cref)ref;
	
	rcdMDIncrRefresh_152 rcd;

	rcd.ChannelID = channelID;
	rcd.ID = get_id();

	rcd.MsgSeqNum = incrRef.get_MsgSeqNum().value();
	rcd.SendingTime = incrRef.get_SendingTime().value();
	rcd.TradeDate = incrRef.get_TradeDate().value();

	MDIncRefresh_152_cref::MDEntries_cref me = incrRef.get_MDEntries();
	rcd.NoMDEntries = me.size();

	tblMDIncrRefresh.push_back(rcd);

	if (rcd.NoMDEntries != 0)
	{
		auto r = incrRef.get_MDEntries();
		AddIncrementalMDEntries(rcd.ID, r);
	}

    
}

void GeneralDB::AddIncrementalMDEntries(uint32_t parentID, MDIncrEntries_ref& ref)
{

	size_t sz = ref.size();
	rcdMDIncrEntry_152 ie;
	ie.ParentID = parentID;

	for (size_t i = 0; i < sz; i++)
	{
		ie.ID = get_id();
		ie.MDUpdateAction = ref[i].get_MDUpdateAction().value();
		ie.MDEntryType = (string)ref[i].get_MDEntryType().value();
		ie.SecurityID = ref[i].get_SecurityID().value();
		ie.RptSeq = ref[i].get_RptSeq().value();
		ie.QuoteCondition = (string)ref[i].get_QuoteCondition().value();
		ie.MDEntryPx = ref[i].get_MDEntryPx().present() ? ref[i].get_MDEntryPx().value().convert_to<double>() : -1;
		ie.MDEntryInterestRate = ref[i].get_MDEntryInterestRate().value().convert_to<double>();
		ie.NumberOfOrders = ref[i].get_NumberOfOrders().value();
		ie.PriceType = (string)ref[i].get_PriceType().value();
		ie.MDEntryTime = ref[i].get_MDEntryTime().value();
		ie.MDEntrySize = ref[i].get_MDEntrySize().present() ? ref[i].get_MDEntrySize().value() : -1;
		ie.MDEntryDate = ref[i].get_MDEntryDate().value();
		ie.MDInsertDate = ref[i].get_MDInsertDate().value();
		ie.MDInsertTime = ref[i].get_MDInsertTime().value();
		ie.MDStreamID = (string)ref[i].get_MDStreamID().value();
		ie.PriceDelta = ref[i].get_PriceDelta().value().convert_to<double>();
		ie.FirstPx = ref[i].get_FirstPx().value().convert_to<double>();
		ie.LastPx = ref[i].get_LastPx().value().convert_to<double>();
		ie.Currency = (string)ref[i].get_Currency().value();
		ie.NetChgPrevDay = ref[i].get_NetChgPrevDay().present() ? ref[i].get_NetChgPrevDay().value().convert_to<double>(): -1;
		ie.SellerDays = ref[i].get_SellerDays().value();
		ie.TradeVolume = ref[i].get_TradeVolume().present() ? ref[i].get_TradeVolume().value() : 0;
		ie.TickDirection = (string)ref[i].get_TickDirection().value();
		ie.TradeCondition = (string)ref[i].get_TradeCondition().value();
		ie.TradingSessionID = ref[i].get_TradingSessionID().value();
		ie.OpenCloseSettlFlag = ref[i].get_OpenCloseSettlFlag().value();
		ie.OrderID = (string)ref[i].get_OrderID().value();
		ie.TradeID = (string)ref[i].get_TradeID().value();
		ie.MDEntryParty = GetMDEntryParty(ref[i]);   // buyer or seller		
		ie.MDEntryPositionNo = ref[i].get_MDEntryPositionNo().value();
		ie.SettPriceType = ref[i].get_SettPriceType().value();
		ie.LastTradeDate = ref[i].get_LastTradeDate().value();
		ie.PriceAdjustmentMethod = ref[i].get_PriceAdjustmentMethod().value();
		ie.PriceBandType = (string)ref[i].get_PriceBandType().value();
		ie.PriceLimitType = ref[i].get_PriceLimitType().value();
		ie.LowLimitPrice = ref[i].get_LowLimitPrice().present() ? ref[i].get_LowLimitPrice().value().convert_to<double>() : -1;
		ie.HighLimitPrice = ref[i].get_HighLimitPrice().present() ? ref[i].get_HighLimitPrice().value().convert_to<double>() : -1;
		ie.TradingReferencePrice = ref[i].get_TradingReferencePrice().present() ? ref[i].get_TradingReferencePrice().value().convert_to<double>() : -1;
		ie.PriceBandMidpointPriceType = ref[i].get_PriceBandMidpointPriceType().value();
		ie.AvgDailyTradedQty = ref[i].get_AvgDailyTradedQty().value();
		ie.ExpireDate = ref[i].get_ExpireDate().value();
		ie.EarlyTermination = ref[i].get_EarlyTermination().value();
		ie.BTBCertIndicator = ref[i].get_BTBCertIndicator().value();
		ie.BTBContractInfo = ref[i].get_BTBContractInfo().value();
		ie.BTBGraceDate = ref[i].get_BTBGraceDate().present() ? ref[i].get_BTBGraceDate().value() : 0;
		ie.MaxTradeVol = ref[i].get_MaxTradeVol().present() ? ref[i].get_MaxTradeVol().value() : 0;
		ie.IndexSeq = ref[i].get_IndexSeq().value();
		ie.NoUnderlyings = ref[i].get_Underlyings().size();

		tblMDIncrEntries.push_back(ie);


		if (ie.NoUnderlyings != 0)
			{
				auto r = ref[i].get_Underlyings();
				AddIncrementalUnderlyings(ie.ID, r);
		}
	}


}

void GeneralDB::AddIncrementalUnderlyings(uint32_t parentID, IncrUnderlyings_ref& ref)
{
	rcdMDEntryUnderlying rcd;
	rcd.ParentID = parentID;

	size_t sz = ref.size();

	for (uint32_t i = 0; i < sz; i++)
	{
		rcd.ID = get_id();
		rcd.UnderlyingSecurityID = ref[i].get_UnderlyingSecurityID().value();
		rcd.UnderlyingPx = ref[i].get_UnderlyingSecurityID().present() ? ref[i].get_UnderlyingPx().value().convert_to<double>() : -1;
		rcd.UnderlyingPxType = ref[i].get_UnderlyingPxType().value();

		tblMDIncrEntryUnderlyings.push_back(rcd);

	}


}


#define op odbcProvider

void GeneralDB::WriteMDSecurityList()
{
	cout << "Saving MDSecurityList table..." << endl;
	string sql = "INSERT INTO tblMDSecurityList (ID, ChannelID, MsgSeqNum, SendingTime, TotNoRelatedSym, LastFragment, NoRelatedSym) VALUES (?,?,?,?,?,?,?)";

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	constexpr int BUF_SZ = 56;
	SQLCHAR sendTime[BUF_SZ];
	SQLLEN len = SQL_NTS;

	uint64_t id;
	uint64_t chID;
	uint64_t seqNum;	
	uint64_t totRel;
	SQLCHAR lastFr[BUF_SZ];
	uint64_t noRel;

	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &id, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &chID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &seqNum, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, sendTime, 0, &len);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &totRel, 0, 0);
	SQLBindParameter(op.hStmt, 6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, lastFr, 0, &len);
	SQLBindParameter(op.hStmt, 7, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &noRel, 0, 0);

	size_t count = 0;

	size_t sz = tblMDSecurityList.size();
	for (int i = 0; i < sz; i++)
	{
		id = tblMDSecurityList[i].ID;
		chID = tblMDSecurityList[i].ChannelID;
		seqNum = tblMDSecurityList[i].MsgSeqNum;
		strcpy((char*)sendTime, tblMDSecurityList[i].SendingTime.c_str());
		totRel = tblMDSecurityList[i].TotNoRelatedSym;
		strcpy((char*)lastFr, tblMDSecurityList[i].LastFragment.c_str());
		noRel = tblMDSecurityList[i].NoRelatedSym;

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		
		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;

}

void GeneralDB::WriteRelatedSym()
{

	cout << "Saving RelatedSym table..." << endl;
	string sql = "INSERT INTO tblRelatedSym (\
											ID, ParentID, SecurityID, Symbol, NoApplIDs, NoSecurityAltIDs, NoUnderLyings, ImpliedMarketIndicator, NoInstrAttrib, NoTickRules, \
											NoLegs, SecurityUpdateAction, NoLots, MinPriceIncrement, TickSizeDenominator, PriceDevisor, MinOrderQty, MaxOrderQty, MultiLegModel, MultiLegPriceMethod, Currency, \
											SettlCurrency, Product, SecurityType, SecuritySubType, SecurityStrategyType, Asset, SecurityDesc, NoShareIssued, MaturityDate, MaturityMonthYear,StrikePrice, StrikeCurrency, \
											ExerciseStyle, PutOrCall, ContractMultiplier, ContractSettlMonth, CFICode, CountryOfIssue, IssueDate, DatedDate, StartDate, EndDate, SettlType, SettlDate,SecurityValidityTimestamp, \
											MarketSegmentID, GovernanceIndicator, CorporateActionEventID, SecurityGroup, SecurityMatchType, MinCrossQty	\
											)\
											VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);


	constexpr int BUF_SZ = 56;
	SQLLEN len = SQL_NTS;

	uint64_t id;
	uint64_t parentID;
	uint64_t SecurityID;
	SQLCHAR Symbol[BUF_SZ];
	uint64_t NoApplIDs;
	uint64_t NoSecurityAltIDs;			// optional
	uint64_t NoUnderlyings;				// opt
	int32_t  ImpliedMarketIndicator;	//opt
	uint64_t NoInstrAttrib;				// opt
	uint64_t NoTickRules;
	uint64_t NoLegs;					// opt
	SQLCHAR SecurityUpdateAction[BUF_SZ];
	uint64_t NoLots;					// opt
	double MinPriceIncrement;			// opt
	uint64_t TickSizeDenominator;		// opt
	double PriceDevisor;				// opt
	uint64_t MinOrderQty;				// opt
	uint64_t MaxOrderQty;				// opt
	int32_t MultiLegModel;				// opt
	int32_t MultiLegPriceMethod;		// opt
	SQLCHAR Currency[BUF_SZ];
	SQLCHAR  SettlCurrency[BUF_SZ];			// opt
	int32_t Product;
	SQLCHAR  SecurityType[BUF_SZ];
	SQLCHAR  SecuritySubType[BUF_SZ];
	SQLCHAR  SecurityStrategyType[BUF_SZ];	// opt
	SQLCHAR  Asset[BUF_SZ];					// opt
	SQLCHAR  SecurityDesc[BUF_SZ];
	uint64_t NoShareIssued;				// opt
	uint64_t MaturityDate;				// opt
	uint64_t MaturityMonthYear;			// opt
	double StrikePrice;					// opt
	SQLCHAR  StrikeCurrency[BUF_SZ];	// opt
	int32_t ExcerciseStyle;				// opt
	int32_t PutOrCalll;					// opt
	double ContractMultipler;			//opt
	uint64_t ContractSettlMonth;		//opt
	SQLCHAR CFICode[BUF_SZ];
	SQLCHAR CountryOfIssue[BUF_SZ];
	uint64_t IssueDate;
	uint64_t DatedDate;					// opt
	uint64_t StartDate;					// opt
	uint64_t EndDate;					// opt
	SQLCHAR SettlType[BUF_SZ];				// opt
	uint64_t SettlDate;					// opt
	uint64_t SecurityValidityTimestamp;
	SQLCHAR MarketSegmentID[BUF_SZ];		// opt
	SQLCHAR GovernanceIndicator[BUF_SZ];	// opt
	int32_t CorporateActionEventID;		// opt
	SQLCHAR SecurityGroup[BUF_SZ];
	int32_t SecurityMatchType;			// opt
	uint64_t MinCrossQty;				// opt

	int i = 1;

	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &id, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &parentID, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SecurityID, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, Symbol, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoApplIDs, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoSecurityAltIDs, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoUnderlyings, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &ImpliedMarketIndicator, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoInstrAttrib, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoTickRules, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoLegs, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, SecurityUpdateAction, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoLots, 0, 0);
    SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &MinPriceIncrement, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &TickSizeDenominator, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &PriceDevisor, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MinOrderQty, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MaxOrderQty, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &MultiLegModel, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &MultiLegPriceMethod, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, Currency, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, SettlCurrency, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &Product, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, SecurityType, 0, &len);
    SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, SecuritySubType, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, SecurityStrategyType, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, Asset, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, SecurityDesc, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoShareIssued, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MaturityDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MaturityMonthYear, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0,  &StrikePrice, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, StrikeCurrency, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &ExcerciseStyle, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &PutOrCalll, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &ContractMultipler, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ContractSettlMonth, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, CFICode, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0,CountryOfIssue, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &IssueDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &DatedDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &StartDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &EndDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, 0, 0, SettlType, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SettlDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SecurityValidityTimestamp, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, MarketSegmentID, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, GovernanceIndicator, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &CorporateActionEventID, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, SecurityGroup, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &SecurityMatchType, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MinCrossQty, 0, 0);

	size_t count = 0;

	size_t sz = tblRelatedSym.size();

	for (int i = 0; i < sz; i++)
	{
		id = tblRelatedSym[i].ID;
		parentID = tblRelatedSym[i].ParentID;
		SecurityID = tblRelatedSym[i].SecurityID;
		strcpy((char*)Symbol, tblRelatedSym[i].Symbol.c_str());
		NoApplIDs = tblRelatedSym[i].NoApplIDs;
		NoSecurityAltIDs = tblRelatedSym[i].NoSecurityAltIDs;				// optional
		NoUnderlyings = tblRelatedSym[i].NoUnderlyings;						// opt
		ImpliedMarketIndicator = tblRelatedSym[i].ImpliedMarketIndicator;	//opt
		NoInstrAttrib = tblRelatedSym[i].NoInstrAttrib;						// opt
		NoTickRules = tblRelatedSym[i].NoTickRules;
		NoLegs = tblRelatedSym[i].NoLegs;					// opt
		strcpy((char*)SecurityUpdateAction, tblRelatedSym[i].SecurityUpdateAction.c_str());
		NoLots = tblRelatedSym[i].NoLots;					// opt
		MinPriceIncrement = tblRelatedSym[i].MinPriceIncrement;			// opt
		TickSizeDenominator = tblRelatedSym[i].TickSizeDenominator;		// opt
		PriceDevisor = tblRelatedSym[i].PriceDevisor;				// opt
		MinOrderQty = tblRelatedSym[i].MinOrderQty;				// opt
		MaxOrderQty = tblRelatedSym[i].MaxOrderQty;				// opt
		MultiLegModel = tblRelatedSym[i].MultiLegModel;				// opt
		MultiLegPriceMethod = tblRelatedSym[i].MultiLegPriceMethod;		// opt
		strcpy((char*)Currency, tblRelatedSym[i].Currency.c_str());
		strcpy((char*)SettlCurrency, tblRelatedSym[i].SettlCurrency.c_str());			// opt
		Product = tblRelatedSym[i].Product;
		strcpy((char*)SecurityType, tblRelatedSym[i].SecurityType.c_str());
		strcpy((char*)SecuritySubType, tblRelatedSym[i].SecuritySubType.c_str());
		strcpy((char*)SecurityStrategyType, tblRelatedSym[i].SecurityStrategyType.c_str());	// opt
		strcpy((char*)Asset, tblRelatedSym[i].Asset.c_str());					// opt
		strcpy((char*)SecurityDesc, tblRelatedSym[i].SecurityDesc.c_str());
		NoShareIssued = tblRelatedSym[i].NoShareIssued;				// opt
		MaturityDate = tblRelatedSym[i].MaturityDate;				// opt
		MaturityMonthYear = tblRelatedSym[i].MaturityMonthYear;			// opt
		StrikePrice = tblRelatedSym[i].StrikePrice;					// opt
		strcpy((char*)StrikeCurrency, tblRelatedSym[i].StrikeCurrency.c_str());	// opt
		ExcerciseStyle = tblRelatedSym[i].ExcerciseStyle;				// opt
		PutOrCalll = tblRelatedSym[i].PutOrCalll;					// opt
		ContractMultipler = tblRelatedSym[i].ContractMultipler;			//opt
		ContractSettlMonth = tblRelatedSym[i].ContractSettlMonth;		//opt
		strcpy((char*)CFICode, tblRelatedSym[i].CFICode.c_str());
		strcpy((char*)CountryOfIssue, tblRelatedSym[i].CountryOfIssue.c_str());
		IssueDate = tblRelatedSym[i].IssueDate;
		DatedDate = tblRelatedSym[i].DatedDate;					// opt
		StartDate = tblRelatedSym[i].StartDate;					// opt
		EndDate = tblRelatedSym[i].EndDate;					// opt
		strcpy((char*)SettlType, tblRelatedSym[i].SettlType.c_str());				// opt
		SettlDate = tblRelatedSym[i].SettlDate;					// opt
		SecurityValidityTimestamp = tblRelatedSym[i].SecurityValidityTimestamp;
		strcpy((char*)MarketSegmentID, tblRelatedSym[i].MarketSegmentID.c_str());		// opt
		strcpy((char*)GovernanceIndicator, tblRelatedSym[i].GovernanceIndicator.c_str());	// opt
		CorporateActionEventID = tblRelatedSym[i].CorporateActionEventID;		// opt
		strcpy((char*)SecurityGroup, tblRelatedSym[i].SecurityGroup.c_str());
		SecurityMatchType = tblRelatedSym[i].SecurityMatchType;			// opt
		MinCrossQty = tblRelatedSym[i].MinCrossQty;				// opt

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			cout << "RelatedSym\nID: " << id << endl << "ParentID: " << parentID << endl;
			
		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;

}

void GeneralDB::WriteApplIDs()
{
	cout << "Saving ApplIDs table..." << endl;
	string sql = "INSERT INTO tblApplIDs (ID, ParentID, ApplID, NoFeedTypes) VALUES (?,?,?,?)";


	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	constexpr int BUF_SZ = 40;
	SQLLEN len = SQL_NTS;

	uint64_t id;
	uint64_t parentID;
	SQLCHAR  applID[BUF_SZ];	
	uint64_t noFeeds;
	
	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &id, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &parentID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, applID, 0, &len);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &noFeeds, 0, 0);
	
	size_t count = 0;

	size_t sz = tblApplIDs.size();
	for (int i = 0; i < sz; i++)
	{
		id = tblApplIDs[i].ID;
		parentID = tblApplIDs[i].ParentID;
		strcpy((char*)applID, tblApplIDs[i].ApplID.c_str());
		noFeeds = tblApplIDs[i].NoFeedTypes;

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//cout << "ApplIDs\nID: " << id << endl << "ParentID: " << parentID << endl;

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;




}

void GeneralDB::WriteFeedTypes()
{

	cout << "Saving FeedTypes table..." << endl;
	string sql = "INSERT INTO tblFeedTypes (ID, ParentID, MDFeedType, MarketDepth) VALUES (?,?,?,?)";


	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	constexpr int BUF_SZ = 40;
	SQLLEN len = SQL_NTS;

	uint64_t id;
	uint64_t parentID;
	SQLCHAR mdFeedType[BUF_SZ];
	uint64_t marketDepth;

	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &id, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &parentID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, mdFeedType, 0, &len);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &marketDepth, 0, 0);

	size_t count = 0;

	size_t sz = tblFeedTypes.size();

	for (auto ft : tblFeedTypes)
	{
		id = ft.ID;
		parentID = ft.ParentID;
		strcpy((char*)mdFeedType, ft.MDFeedType.c_str());
		marketDepth = ft.MarketDepth;

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			cout << "FeedTypes\nID: " << id << endl << "ParentID: " << parentID << endl;

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;

}

void GeneralDB::WriteSecurityAltIDs()
{
	cout << "Saving SecurityAltlIDs table..." << endl;
	string sql = "INSERT INTO tblSecurityAltIDs (ID, ParentID, SecurityAltID, SecurityAltIDSource) VALUES (?,?,?,?)";


	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	constexpr int BUF_SZ = 56;
	SQLLEN len = SQL_NTS;

	uint64_t id;
	uint64_t parentID;
	SQLCHAR  SecAltID[BUF_SZ];
	SQLCHAR  SecAltIDSource[BUF_SZ];
	
	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &id, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &parentID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, SecAltID, 0, &len);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, SecAltIDSource, 0, &len);

	size_t count = 0;

	size_t sz = tblSecurityAltIDs.size();
	for (int i = 0; i < sz; i++)
	{
		id = tblSecurityAltIDs[i].ID;
		parentID = tblSecurityAltIDs[i].ParentID;
		strcpy((char*)SecAltID, tblSecurityAltIDs[i].SecurityAltID.c_str());
		strcpy((char*)SecAltIDSource, tblSecurityAltIDs[i].SecurityAltIDSource.c_str());

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//cout << "SecurityAltIDs\nID: " << id << endl << "ParentID: " << parentID << endl;

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;

}

void GeneralDB::WriteSecurityUnderlyings()
{
	cout << "Saving Underlyings table..." << endl;
	string sql = "INSERT INTO tblSecurityUnderlyings (ID, ParentID, UnderlyingSymbol, UnderlyingSecurityID, IndexPct, IndexTheoreticalQty) VALUES (?,?,?,?,?,?)";


	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	constexpr int BUF_SZ = 56;
	SQLLEN len = SQL_NTS;

	uint64_t ID;
	uint64_t ParentID;
	SQLCHAR  UnderlyingSymbol[BUF_SZ];
	uint64_t UnderlyingSecurityID;
	double IndexPct;
	double IndexTheoreticalQty;



	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ParentID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, UnderlyingSymbol, 0, &len);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &UnderlyingSecurityID, 0, 0);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &IndexPct, 0, 0);
	SQLBindParameter(op.hStmt, 6, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &IndexTheoreticalQty, 0, 0);

	size_t count = 0;

	size_t sz = tblSecurityUnderlyings.size();
	for (int i = 0; i < sz; i++)
	{
		ID = tblSecurityUnderlyings[i].ID;
		ParentID = tblSecurityUnderlyings[i].ParentID;
		strcpy((char*)UnderlyingSymbol, tblSecurityUnderlyings[i].UnderlyingSymbol.c_str());
		UnderlyingSecurityID = tblSecurityUnderlyings[i].UnderlyingSecurityID;
		IndexPct = tblSecurityUnderlyings[i].IndexPct;
		IndexTheoreticalQty = tblSecurityUnderlyings[i].IndexTheoreticalQty;

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//cout << "Undelyings\nID: " << id << endl << "ParentID: " << parentID << endl;

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;

}

void GeneralDB::WriteInstrAttrib()
{

	cout << "Saving InstrAttribs table..." << endl;
	string sql = "INSERT INTO tblInstrAttribs (ID, ParentID, InstrAttribType, InstrAttribValue) VALUES (?,?,?,?)";


	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	constexpr int BUF_SZ = 56;
	SQLLEN len = SQL_NTS;

	uint64_t ID;
	uint64_t ParentID;
	int32_t InstrAttribType;
	SQLCHAR InstrAttribValue[BUF_SZ];



	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ParentID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &InstrAttribType, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, InstrAttribValue, 0, &len);
	
	size_t count = 0;

	size_t sz = tblInstrAttribs.size();
	for (int i = 0; i < sz; i++)
	{
		ID = tblInstrAttribs[i].ID;
		ParentID = tblInstrAttribs[i].ParentID;
		InstrAttribType = tblInstrAttribs[i].InstrAttribType;
		strcpy((char*)InstrAttribValue, tblInstrAttribs[i].InstrAttribValue.c_str());
		

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//cout << "InstrAttribs\nID: " << id << endl << "ParentID: " << parentID << endl;

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;


}

void GeneralDB::WriteTickRules()
{
	cout << "Saving TickRules table..." << endl;
	string sql = "INSERT INTO tblTickRules (ID, ParentID, StartTickPriceRange, EndTickPriceRange, TickIncrement, TickRuleType) VALUES (?,?,?,?,?,?)";


	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	constexpr int BUF_SZ = 56;
	SQLLEN len = SQL_NTS;

	uint64_t ID;
	uint64_t ParentID;
	double StartTickPriceRange;
	double EndTickPriceRange;
	double TickIncrement;
	int32_t TickRuleType;


	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ParentID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &StartTickPriceRange, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &EndTickPriceRange, 0, 0);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &TickIncrement, 0, 0);
	SQLBindParameter(op.hStmt, 6, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &TickRuleType, 0, 0);
	
	size_t count = 0;

	size_t sz = tblTickRules.size();
	for (int i = 0; i < sz; i++)
	{
		ID = tblTickRules[i].ID;
		ParentID = tblTickRules[i].ParentID;
		StartTickPriceRange = tblTickRules[i].StartTickPriceRange;
		EndTickPriceRange = tblTickRules[i].EndTickPriceRange;
		TickIncrement = tblTickRules[i].TickIncrement;
		TickRuleType = tblTickRules[i].TickRuleType;

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//cout << "InstrAttribs\nID: " << id << endl << "ParentID: " << parentID << endl;

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;

}

void GeneralDB::WriteLegs()
{
	cout << "Saving Legs table..." << endl;
	string sql = "INSERT INTO tblLegs (ID, ParentID, LegSymbol, LegSecurityID, LegRatioQty, LegSecurityType, LegSide) VALUES (?,?,?,?,?,?,?)";


	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	constexpr int BUF_SZ = 56;
	SQLLEN len = SQL_NTS;

	uint64_t ID;
	uint64_t ParentID;
	SQLCHAR LegSymbol[BUF_SZ];
	uint64_t LegSecurityID;
	double LegRatioQty;
	SQLCHAR LegSecurityType[BUF_SZ];
	int32_t LegSide;


	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ParentID, 0, &len);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, LegSymbol, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &LegSecurityID, 0, 0);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &LegRatioQty, 0, 0);
	SQLBindParameter(op.hStmt, 6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, LegSecurityType, 0, &len);
	SQLBindParameter(op.hStmt, 7, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &LegSide, 0, 0);

	size_t count = 0;

	size_t sz = tblLegs.size();
	for (int i = 0; i < sz; i++)
	{
		ID = tblLegs[i].ID;
		ParentID = tblLegs[i].ParentID;
		strcpy((char*)LegSymbol, tblLegs[i].LegSymbol.c_str());
		LegSecurityID = tblLegs[i].LegSecurityID;
		LegRatioQty = tblLegs[i].LegRatioQty;
		strcpy((char*)LegSecurityType, tblLegs[i].LegSecurityType.c_str());
		LegSide = tblLegs[i].LegSide;

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//cout << "Legs\nID: " << id << endl << "ParentID: " << parentID << endl;

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;

}

void GeneralDB::WriteLots()
{
	cout << "Saving Lots table..." << endl;
	string sql = "INSERT INTO tblLots (ID, ParentID, LotType, MinLotSize) VALUES (?,?,?,?)";


	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	uint64_t ID;
	uint64_t ParentID;
	int32_t LotType;
	uint64_t MinLotSize;

	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ParentID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &LotType, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MinLotSize, 0, 0);

	size_t count = 0;

	size_t sz = tblLots.size();
	for (int i = 0; i < sz; i++)
	{
		ID = tblLots[i].ID;
		ParentID = tblLots[i].ParentID;
		LotType = tblLots[i].LotType;
		MinLotSize = tblLots[i].MinLotSize;


		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//cout << "Lots\nID: " << id << endl << "ParentID: " << parentID << endl;

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;


}

void GeneralDB::WriteMDSnapshot()
{

	cout << "Saving MDSnapshotFullRefresh table..." << endl;
	string sql = "INSERT INTO tblMDSnapshotFullRefresh \
													(\
													ID, ChannelID, MsgSeqNum, SendingTime, LastMsgSeqNumProcessed, TotNumReports, TradeDate, MDReqID,MarketDepth, RptSeq, SecurityID, NoMDEntries \
													) \
													VALUES (?,?,?,?,?,?,?,?,?,?,?,?)";

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	const int BUF_SZ = 56;
	SQLLEN len = SQL_NTS;

	uint64_t ID;
	uint64_t ChannelID;
	uint64_t MsgSeqNum;
	uint64_t SendingTime;
	uint64_t LastMsgSeqNumProcessed;
	uint64_t TotNumReports;
	uint64_t TradeDate;
	SQLCHAR MDReqID[BUF_SZ];
	int32_t MarketDepth;
	uint64_t RptSeq;
	uint64_t SecurityID;
	uint64_t NoMDEntries;

	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ChannelID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MsgSeqNum, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SendingTime, 0, 0);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &LastMsgSeqNumProcessed, 0, 0);
	SQLBindParameter(op.hStmt, 6, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &TotNumReports, 0, 0);
	SQLBindParameter(op.hStmt, 7, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &TradeDate, 0, 0);
	SQLBindParameter(op.hStmt, 8, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, MDReqID, 0, &len);
	SQLBindParameter(op.hStmt, 9, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &MarketDepth, 0, 0);
	SQLBindParameter(op.hStmt, 10, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &RptSeq, 0, 0);
	SQLBindParameter(op.hStmt, 11, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SecurityID, 0, 0);
	SQLBindParameter(op.hStmt, 12, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoMDEntries, 0, 0);


	size_t count = 0;

	size_t sz = tblMDSnapshotFullRefresh.size();
	for (int i = 0; i < sz; i++)
	{
		ID = tblMDSnapshotFullRefresh[i].ID;
		ChannelID = tblMDSnapshotFullRefresh[i].ChannelID;
		MsgSeqNum = tblMDSnapshotFullRefresh[i].MsgSeqNum;
		SendingTime = tblMDSnapshotFullRefresh[i].SendingTime;
		LastMsgSeqNumProcessed = tblMDSnapshotFullRefresh[i].LastMsgSeqNumProcessed;
		TotNumReports = tblMDSnapshotFullRefresh[i].TotNumReports;
		TradeDate = tblMDSnapshotFullRefresh[i].TradeDate;
		strcpy((char*)MDReqID, tblMDSnapshotFullRefresh[i].MDReqID.c_str());
		MarketDepth = tblMDSnapshotFullRefresh[i].MarketDepth;
		RptSeq = tblMDSnapshotFullRefresh[i].RptSeq;
		SecurityID = tblMDSnapshotFullRefresh[i].SecurityID;
		NoMDEntries = tblMDSnapshotFullRefresh[i].NoMDEntries;
		
		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;


}

void GeneralDB::WriteMDSnapshotEntries()
{
	cout << "Saving MDSnapshotEntries table..." << endl;
	string sql = "INSERT INTO tblMDSnapshotEntries \
													(\
													ID, ParentID, MDEntryType, Currency, MDEntryPx, MDEntryInterestRate, IndexSeq, MDEntrySize, TradeVolume, MDEntryDate, MDEntryTime, MDInsertDate, MDInsertTime, TickDirection, \
													NetChgPrevDay, MDStreamID, PriceDelta, FirstPx, LastPx, PriceType, TradingSessionSubID, SecurityTradingStatus, TradSesOpenTime, TradingSessionID, SecurityTradingEvent, TradeCondition, \
													OpenCloseSettlFlag, OrderID, TradeID, MDEntryParty, QuoteCondition, NumberOfOrders, MDEntryPositionNo, SellerDays, SettPriceType, LastTradeDate, PriceAdjustmentMethod, PriceLimitType, \
													LowLimitPrice, HighLimitPrice, PriceBandMidpointPriceType, AvgDailyTradedQty, ExpireDate, EarlyTermination, BTBCertIndicator, BTBContractInfo, BTBGraceDate, MaxTradeVol, PriceBandType, NoUnderlyings  \
													)\
													VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)" ;

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	constexpr int BUF_SZ = 56;
	SQLLEN len = SQL_NTS;

	uint64_t ID;
	uint64_t ParentID;
	SQLCHAR MDEntryType[BUF_SZ];
	SQLCHAR Currency[BUF_SZ];
	double MDEntryPx;
	double MDEntryInterestRate;
	uint64_t IndexSeq;
	int64_t MDEntrySize;
	int64_t TradeVolume;
	uint64_t MDEntryDate;
	SQLCHAR MDEntryTime[BUF_SZ];
	uint64_t MDInsertDate;
	uint64_t MDInsertTime;
	SQLCHAR TickDirection[BUF_SZ];
	double NetChgPrevDay;
	SQLCHAR MDStreamID[BUF_SZ];
	double PriceDelta;
	double FirstPx;
	double	LastPx;
	SQLCHAR PriceType[BUF_SZ];
	SQLCHAR TradingSessionSubID[BUF_SZ];
	uint64_t SecurityTradingStatus;
	uint64_t  TradSesOpenTime;
	uint64_t TradingSessionID;
	uint64_t SecurityTradingEvent;
	SQLCHAR TradeCondition[BUF_SZ];
	uint64_t OpenCloseSettlFlag;
	SQLCHAR OrderID[BUF_SZ];
	SQLCHAR	TradeID[BUF_SZ];
	SQLCHAR MDEntryParty[BUF_SZ]; // buyer or seller  
	SQLCHAR QuoteCondition[BUF_SZ];
	uint64_t NumberOfOrders;
	uint64_t MDEntryPositionNo;
	uint64_t SellerDays;
	uint64_t SettPriceType;
	uint64_t LastTradeDate;	
	uint64_t PriceAdjustmentMethod;
	uint64_t PriceLimitType;
	double  LowLimitPrice;
	double HighLimitPrice;
	uint64_t PriceBandMidpointPriceType;
	uint64_t AvgDailyTradedQty;
	uint64_t ExpireDate;
	uint64_t EarlyTermination;
	uint64_t BTBCertIndicator;
	uint64_t BTBContractInfo;
	uint64_t BTBGraceDate;
	uint64_t MaxTradeVol;
	SQLCHAR PriceBandType[BUF_SZ];
	uint64_t NoUnderlyings;


	int i = 1;

	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ParentID, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, MDEntryType, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, Currency, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &MDEntryPx, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &MDEntryInterestRate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &IndexSeq, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDEntrySize, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &TradeVolume, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDEntryDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, MDEntryTime, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDInsertDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDInsertTime, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, TickDirection, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &NetChgPrevDay, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, MDStreamID, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &PriceDelta, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &FirstPx, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &LastPx, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, PriceType, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, TradingSessionSubID, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SecurityTradingStatus, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &TradSesOpenTime, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &TradingSessionID, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SecurityTradingEvent, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, TradeCondition, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &OpenCloseSettlFlag, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, OrderID, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, TradeID, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, MDEntryParty, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, QuoteCondition, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NumberOfOrders, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDEntryPositionNo, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SellerDays, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SettPriceType, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &LastTradeDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &PriceAdjustmentMethod, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &PriceLimitType, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &LowLimitPrice, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &HighLimitPrice, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &PriceBandMidpointPriceType, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &AvgDailyTradedQty, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ExpireDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &EarlyTermination, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &BTBCertIndicator, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &BTBContractInfo, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &BTBGraceDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MaxTradeVol, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, PriceBandType, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoUnderlyings, 0, 0);


	size_t count = 0;

	size_t sz = tblMDSnapshotEntries.size();
	for (int i = 0; i < sz; i++)
	{
		ID = tblMDSnapshotEntries[i].ID;
		ParentID = tblMDSnapshotEntries[i].ParentID;
		strcpy((char*)MDEntryType, tblMDSnapshotEntries[i].MDEntryType.c_str());
		strcpy((char*)Currency, tblMDSnapshotEntries[i].Currency.c_str());
		MDEntryPx = tblMDSnapshotEntries[i].MDEntryPx;
		MDEntryInterestRate = tblMDSnapshotEntries[i].MDEntryInterestRate;
		IndexSeq = tblMDSnapshotEntries[i].IndexSeq;
		MDEntrySize = tblMDSnapshotEntries[i].MDEntrySize;
		TradeVolume = tblMDSnapshotEntries[i].TradeVolume;
		MDEntryDate = tblMDSnapshotEntries[i].MDEntryDate;
		strcpy((char*)MDEntryTime, tblMDSnapshotEntries[i].MDEntryTime.c_str());
		MDInsertDate = tblMDSnapshotEntries[i].MDInsertDate;
		MDInsertTime = tblMDSnapshotEntries[i].MDInsertTime;
		strcpy((char*)TickDirection, tblMDSnapshotEntries[i].TickDirection.c_str());
		NetChgPrevDay = tblMDSnapshotEntries[i].NetChgPrevDay;
		strcpy((char*)MDStreamID, tblMDSnapshotEntries[i].MDStreamID.c_str());
		PriceDelta = tblMDSnapshotEntries[i].PriceDelta;
		FirstPx = tblMDSnapshotEntries[i].FirstPx;
		LastPx = tblMDSnapshotEntries[i].LastPx;

		strcpy((char*)PriceType, tblMDSnapshotEntries[i].PriceType.c_str());
		strcpy((char*)TradingSessionSubID, tblMDSnapshotEntries[i].TradingSessionSubID.c_str());
		SecurityTradingStatus = tblMDSnapshotEntries[i].SecurityTradingStatus;
		TradSesOpenTime = tblMDSnapshotEntries[i].TradSesOpenTime;
		TradingSessionID = tblMDSnapshotEntries[i].TradingSessionID;
		SecurityTradingEvent = tblMDSnapshotEntries[i].SecurityTradingEvent;
		strcpy((char*)TradeCondition, tblMDSnapshotEntries[i].TradeCondition.c_str());
		OpenCloseSettlFlag = tblMDSnapshotEntries[i].OpenCloseSettlFlag;
		strcpy((char*)OrderID, tblMDSnapshotEntries[i].OrderID.c_str());
		strcpy((char*)TradeID, tblMDSnapshotEntries[i].TradeID.c_str());
		strcpy((char*)MDEntryParty, tblMDSnapshotEntries[i].MDEntryParty.c_str()); // buyer or seller  
		strcpy((char*)QuoteCondition, tblMDSnapshotEntries[i].QuoteCondition.c_str());
		NumberOfOrders = tblMDSnapshotEntries[i].NumberOfOrders;
		MDEntryPositionNo = tblMDSnapshotEntries[i].MDEntryPositionNo;
		SellerDays = tblMDSnapshotEntries[i].SellerDays;
		SettPriceType = tblMDSnapshotEntries[i].SettPriceType;
		LastTradeDate = tblMDSnapshotEntries[i].LastTradeDate;

		PriceAdjustmentMethod = tblMDSnapshotEntries[i].PriceAdjustmentMethod;
		PriceLimitType = tblMDSnapshotEntries[i].PriceLimitType;
		LowLimitPrice = tblMDSnapshotEntries[i].LowLimitPrice;
		HighLimitPrice = tblMDSnapshotEntries[i].HighLimitPrice;
		PriceBandMidpointPriceType = tblMDSnapshotEntries[i].PriceBandMidpointPriceType;
		AvgDailyTradedQty = tblMDSnapshotEntries[i].AvgDailyTradedQty;
		ExpireDate = tblMDSnapshotEntries[i].ExpireDate;
		EarlyTermination = tblMDSnapshotEntries[i].EarlyTermination;
		BTBCertIndicator = tblMDSnapshotEntries[i].BTBCertIndicator;
		BTBContractInfo = tblMDSnapshotEntries[i].BTBContractInfo;
		BTBGraceDate = tblMDSnapshotEntries[i].BTBGraceDate;
		MaxTradeVol = tblMDSnapshotEntries[i].MaxTradeVol;
		strcpy((char*)PriceBandType, tblMDSnapshotEntries[i].PriceBandType.c_str());
		NoUnderlyings = tblMDSnapshotEntries[i].NoUnderlyings;

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;




}

void GeneralDB::WriteSnapshorMDEntryUnderlyings()
{

	cout << "Saving MDSnapshotEntryUnderlyings table..." << endl;
	string sql = "INSERT INTO tblSnapshotMDEntryUnderlyings (ID, ParentID, UnderlyingSecurityID, UnderlyingPx, UnderlyingPxType) VALUES (?,?,?,?,?)";


	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	uint32_t ID;
	uint32_t ParentID;
	uint64_t UnderlyingSecurityID;
	double UnderlyingPx;
	uint64_t UnderlyingPxType;


	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ParentID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &UnderlyingSecurityID, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &UnderlyingPx, 0, 0);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &UnderlyingPxType, 0, 0);
	
	
	

	size_t count = 0;

	size_t sz = tblMDSnapshotEntryUnderlyings.size();
	for (auto r : tblMDSnapshotEntryUnderlyings)
	{
		ID = r.ID;
		ParentID = r.ParentID;
		UnderlyingSecurityID = r.UnderlyingSecurityID;
		UnderlyingPx = r.UnderlyingPx;
		UnderlyingPxType = r.UnderlyingPxType;
		
		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//cout << "Undelyings\nID: " << id << endl << "ParentID: " << parentID << endl;

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;


}

void GeneralDB::WriteIncremental()
{
	cout << "Saving MDIncrRefresh table..." << endl;
	string sql = "INSERT INTO tblMDIncrRefresh (ID, ChannelID, MsgSeqNum, SendingTime, TradeDate, NoMDEntries) VALUES (?,?,?,?,?,?)";

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	uint64_t ID;
	uint64_t ChannelID;
	uint64_t MsgSeqNum;
	uint64_t SendingTime;
	uint64_t TradeDate;
	uint64_t NoMDEntries;

	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ChannelID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MsgSeqNum, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SendingTime, 0, 0);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &TradeDate, 0, 0);
	SQLBindParameter(op.hStmt, 6, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoMDEntries, 0, 0);

	size_t count = 0;

	size_t sz = tblMDIncrRefresh.size();
	for (int i = 0; i < sz; i++)
	{
		ID = tblMDIncrRefresh[i].ID;
		ChannelID = tblMDIncrRefresh[i].ChannelID;
		MsgSeqNum = tblMDIncrRefresh[i].MsgSeqNum;
		SendingTime = tblMDIncrRefresh[i].SendingTime;
		TradeDate = tblMDIncrRefresh[i].TradeDate;
		NoMDEntries = tblMDIncrRefresh[i].NoMDEntries;

		rc = SQLExecute(op.hStmt);

		count++;
		if (!(count % INCR_PROGRESS_TICKER))
			cout << '.';

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			cout << "ID: " << ID << "  ChannelID: " << ChannelID << endl;

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "\n  Discarded " << (sz - count) << " records." << endl;




}

void GeneralDB::WriteMDIncrementalEntries()
{
	cout << "Saving MDIncrEntries table..." << endl;
	string sql = "INSERT INTO tblMDIncrEntries \
    (\
		ID, ParentID, MDUpdateAction, MDEntryType, SecurityID, RptSeq, QuoteCondition, MDEntryPx, MDEntryInterestRate, NumberOfOrders, \
		PriceType, MDEntryTime, MDEntrySize, MDentryDate, MDInsertDate, MDInsertTime,  MDStreamID, PriceDelta, FirstPx, LastPx, \
		Currency, NetChgPrevDay, SellerDays, TradeVolume, TickDirection, TradeCondition, TradingSessionID, OpenCloseSettlFlag, OrderID, TradeID, \
		MDEntryParty, MDEntryPositionNo, SettPriceType, LastTradeDate,  PriceAdjustmentMethod, PriceBandType, PriceLimitType, LowLimitPrice, HighLimitPrice, TradingReferencePrice, \
		PriceBandMidpointPriceType, AvgDailyTradedQty, ExpireDate, EarlyTermination, BTBCertIndicator, BTBContractInfo, BTBGraceDate, MaxTradeVol, IndexSeq, NoUnderlyings\
	)\
		VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)";

	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	constexpr int BUF_SZ = 56;
	SQLLEN len = SQL_NTS;

	uint64_t ID;
	uint64_t ParentID;
	uint64_t MDUpdateAction;
	SQLCHAR MDEntryType[BUF_SZ];
	uint64_t SecurityID;
	uint64_t RptSeq;
	SQLCHAR QuoteCondition[BUF_SZ];
	double MDEntryPx;
	double MDEntryInterestRate;
	uint64_t NumberOfOrders;
	SQLCHAR PriceType[BUF_SZ];
	uint64_t MDEntryTime;
	int64_t MDEntrySize;
	uint64_t MDEntryDate;
	uint64_t MDInsertDate;
	uint64_t MDInsertTime;
	SQLCHAR MDStreamID[BUF_SZ];
	double PriceDelta;
	double FirstPx;
	double LastPx;
	SQLCHAR Currency[BUF_SZ];
	double NetChgPrevDay;
	uint64_t SellerDays;
	uint64_t TradeVolume;
	SQLCHAR TickDirection[BUF_SZ];
	SQLCHAR TradeCondition[BUF_SZ];
	uint64_t TradingSessionID;
	uint64_t OpenCloseSettlFlag;
	SQLCHAR OrderID[BUF_SZ];
	SQLCHAR TradeID[BUF_SZ];
	SQLCHAR MDEntryParty[BUF_SZ];
	uint64_t MDEntryPositionNo;
	uint64_t SettPriceType;
	uint64_t LastTradeDate;
	uint64_t PriceAdjustmentMethod;
	SQLCHAR PriceBandType[BUF_SZ];
	uint64_t PriceLimitType;
	double LowLimitPrice;
	double HighLimitPrice;
	double TradingReferencePrice;
	uint64_t PriceBandMidpointPriceType;
	uint64_t AvgDailyTradedQty;
	uint64_t ExpireDate;
	uint64_t EarlyTermination;
	uint64_t BTBCertIndicator;
	uint64_t BTBContractInfo;
	uint64_t BTBGraceDate;
	uint64_t MaxTradeVol;
	uint64_t IndexSeq;
	uint64_t NoUnderlyings;
	

	int i = 1;

	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ParentID, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDUpdateAction, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, MDEntryType, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SecurityID, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &RptSeq, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, QuoteCondition, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &MDEntryPx, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &MDEntryInterestRate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NumberOfOrders, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, &PriceType, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDEntryTime, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDEntrySize, 0, 0);	
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDEntryDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDInsertDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDInsertTime, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, MDStreamID, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &PriceDelta, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &FirstPx, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &LastPx, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, Currency, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &NetChgPrevDay, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SellerDays, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &TradeVolume, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, TickDirection, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, TradeCondition, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &TradingSessionID, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &OpenCloseSettlFlag, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, OrderID, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, TradeID, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, MDEntryParty, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MDEntryPositionNo, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &SettPriceType, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &LastTradeDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &PriceAdjustmentMethod, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, BUF_SZ, 0, PriceBandType, 0, &len);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &PriceLimitType, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &LowLimitPrice, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &HighLimitPrice, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &TradingReferencePrice, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &PriceBandMidpointPriceType, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &AvgDailyTradedQty, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ExpireDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &EarlyTermination, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &BTBCertIndicator, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &BTBContractInfo, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &BTBGraceDate, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &MaxTradeVol, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &IndexSeq, 0, 0);
	SQLBindParameter(op.hStmt, i++, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &NoUnderlyings, 0, 0);
	
	
	size_t count = 0;

	size_t sz = tblMDIncrEntries.size();

	for (auto r : tblMDIncrEntries)
	{
		ID = r.ID;
		ParentID = r.ParentID;
		MDUpdateAction = r.MDUpdateAction;
		strcpy((char*)MDEntryType,r.MDEntryType.c_str());
		SecurityID = r.SecurityID;
		RptSeq = r.RptSeq;
		strcpy((char*)QuoteCondition, r.QuoteCondition.c_str());
		MDEntryPx = r.MDEntryPx;
		MDEntryInterestRate = r.MDEntryInterestRate;
		NumberOfOrders = r.NumberOfOrders;
		strcpy((char*)PriceType, r.PriceType.c_str());
		MDEntryTime = r.MDEntryTime;
		MDEntrySize = r.MDEntrySize;
		MDEntryDate = r.MDEntryDate;
		MDInsertDate = r.MDInsertDate;
		MDInsertTime = r.MDInsertTime;
		strcpy((char*)MDStreamID, r.MDStreamID.c_str());
		PriceDelta = r.PriceDelta;
		FirstPx = r.FirstPx;
		LastPx = r.LastPx;
		strcpy((char*)Currency, r.Currency.c_str());
		NetChgPrevDay = r.NetChgPrevDay;
		SellerDays = r.SellerDays;
		TradeVolume = r.TradeVolume;
		strcpy((char*)TickDirection, r.TickDirection.c_str());
		strcpy((char*)TradeCondition, r.TradeCondition.c_str());
		TradingSessionID = r.TradingSessionID;
		OpenCloseSettlFlag = r.OpenCloseSettlFlag;
		strcpy((char*)OrderID, r.OrderID.c_str());
		strcpy((char*)TradeID, r.TradeID.c_str());
		strcpy((char*)MDEntryParty, r.MDEntryParty.c_str());
		MDEntryPositionNo = r.MDEntryPositionNo;
		SettPriceType = r.SettPriceType;
		LastTradeDate = r.LastTradeDate;
		PriceAdjustmentMethod = r.PriceAdjustmentMethod;
		strcpy((char*)PriceBandType, r.PriceBandType.c_str());
		PriceLimitType = r.PriceLimitType;
		LowLimitPrice = r.LowLimitPrice;
		HighLimitPrice = r.HighLimitPrice;
		TradingReferencePrice = r.TradingReferencePrice;
		PriceBandMidpointPriceType = r.PriceBandMidpointPriceType;
		AvgDailyTradedQty = r.AvgDailyTradedQty;
		ExpireDate = r.ExpireDate;
		EarlyTermination = r.EarlyTermination;
		BTBCertIndicator = r.BTBCertIndicator;
		BTBContractInfo = r.BTBContractInfo;
		BTBGraceDate = BTBGraceDate;
		MaxTradeVol = r.MaxTradeVol;
		IndexSeq =r.IndexSeq;
		NoUnderlyings = r.NoUnderlyings;


		rc = SQLExecute(op.hStmt);

		count++;
		if (!(count % INCR_PROGRESS_TICKER))
			cout << '.';

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "\n  Discarded " << (sz - count) << " records." << endl;

}

void GeneralDB::WriteMDIncrementalEntryUnderlyings()
{


	cout << "Saving MDIncrUnderlyings table..." << endl;
	string sql = "INSERT INTO tblIncrUnderlyings (ID, ParentID, UnderlyingSecurityID, UnderlyingPx, UnderlyingPxType) VALUES (?,?,?,?,?)";


	SQLRETURN rc = SQLSetConnectAttr(op.hDbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, SQL_IS_UINTEGER);
	if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
	{
		HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
		throw exception("Failed to switch AUTOCOMMIT off ");
	}

	rc = SQLPrepareA(op.hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

	uint32_t ID;
	uint32_t ParentID;
	uint64_t UnderlyingSecurityID;
	double UnderlyingPx;
	uint64_t UnderlyingPxType;


	SQLBindParameter(op.hStmt, 1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ID, 0, 0);
	SQLBindParameter(op.hStmt, 2, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &ParentID, 0, 0);
	SQLBindParameter(op.hStmt, 3, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &UnderlyingSecurityID, 0, 0);
	SQLBindParameter(op.hStmt, 4, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &UnderlyingPx, 0, 0);
	SQLBindParameter(op.hStmt, 5, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &UnderlyingPxType, 0, 0);




	size_t count = 0;

	size_t sz = tblMDIncrEntryUnderlyings.size();
	for (auto r : tblMDIncrEntryUnderlyings)
	{
		ID = r.ID;
		ParentID = r.ParentID;
		UnderlyingSecurityID = r.UnderlyingSecurityID;
		UnderlyingPx = r.UnderlyingPx;
		UnderlyingPxType = r.UnderlyingPxType;

		rc = SQLExecute(op.hStmt);

		count++;

		if (rc != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
		{
			count--;
			HandleDiagnosticRecord(op.hStmt, SQL_HANDLE_STMT, rc);
			//cout << "Undelyings\nID: " << id << endl << "ParentID: " << parentID << endl;

		}
	}

	rc = SQLEndTran(SQL_HANDLE_DBC, op.hDbc, SQL_COMMIT);

	SQLFreeStmt(op.hStmt, SQL_CLOSE);
	SQLFreeStmt(op.hStmt, SQL_RESET_PARAMS);

	cout << "  Discarded " << (sz - count) << " records." << endl;




}

void GeneralDB::PrintDBStatistics()
{
	uint32_t totChannels = tblChannels.size();
	uint32_t totSecurity = tblMDSecurityList.size();
	uint32_t totRelatedSym = tblRelatedSym.size();
	uint32_t totApplIDs = tblApplIDs.size();
	uint32_t totFeedTypes = tblFeedTypes.size();
	uint32_t totSecurityAltIDs = tblSecurityAltIDs.size();
	uint32_t totUnderlyings = tblSecurityUnderlyings.size();
	uint32_t totInstrAttribs = tblInstrAttribs.size();
	uint32_t totTickRules = tblTickRules.size();
	uint32_t totLegs = tblLegs.size();
	uint32_t totLots = tblLots.size();
	uint32_t totMDSnapshots = tblMDSnapshotFullRefresh.size();
	uint32_t totMDSnapshotEntries = tblMDSnapshotEntries.size();
	uint32_t totMDSnapshotEntryUnderlyings = tblMDSnapshotEntryUnderlyings.size();
	uint32_t totMDIncrRefresh = tblMDIncrRefresh.size();
	uint32_t totMDIncrEntries = tblMDIncrEntries.size();
	uint32_t totMDIncrUnderlyings = tblMDIncrEntryUnderlyings.size();

	int w = 32;
	cout << endl << "***** Database statistics (No. of records) *****" << endl;
	cout << setw(w) << left << "Channels:" << right << totChannels << endl <<
		setw(w) << left << "MDSecurityList:" << right << totSecurity << endl <<
		setw(w) << left << "  RelatedSym:" << right << totRelatedSym << endl <<
		setw(w) << left << "    ApplIDs:" << right << totApplIDs << endl <<
		setw(w) << left << "    FeedTypes:" << right << totFeedTypes << endl <<
		setw(w) << left << "    SecurityAltIDs: " << right << totSecurityAltIDs << endl <<
		setw(w) << left << "    Underlyings: " << right << totUnderlyings << endl <<
		setw(w) << left << "    InstrAttribs: " << right << totInstrAttribs << endl <<
		setw(w) << left << "    TickRules: " << right << totTickRules << endl <<
		setw(w) << left << "    Legs: " << right << totLegs << endl <<
		setw(w) << left << "    Lots: " << right << totLots << endl <<
		setw(w) << left << "MDSnapshots: " << right << totMDSnapshots << endl <<
		setw(w) << left << "  MDSnapshotEntries: " << right << totMDSnapshotEntries << endl <<
		setw(w) << left << "    Underlyings: " << right << totMDSnapshotEntryUnderlyings << endl <<
		setw(w) << left << "MDIncrRefresh: " << right << totMDIncrRefresh << endl <<
		setw(w) << left << "  MDIncrEntries: " << right << totMDIncrEntries << endl << 
		setw(w) << left << "    Underlyings: " << right << totMDIncrUnderlyings << endl;

}

void GeneralDB::Release()
{
	tblMDSecurityList.clear();
	tblRelatedSym.clear();
	tblApplIDs.clear();
	tblFeedTypes.clear();
	tblSecurityAltIDs.clear();
	tblSecurityUnderlyings.clear();
	tblInstrAttribs.clear();
	tblTickRules.clear();
	tblLegs.clear();

	tblMDSnapshotFullRefresh.clear();
	tblMDSnapshotEntries.clear();
	tblMDSnapshotEntryUnderlyings.clear();
	
	tblMDIncrRefresh.clear();
	tblMDIncrEntries.clear();
	tblMDIncrEntryUnderlyings.clear();
	

	Database::Release();
}

GeneralDB::~GeneralDB()
{
	Release();
}

